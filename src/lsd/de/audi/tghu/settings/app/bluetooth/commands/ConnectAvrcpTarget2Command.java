/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.settings.app.bluetooth.commands;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.commandlist.CommandList;
import de.audi.tghu.settings.app.bluetooth.BluetoothApplication;
import de.audi.tghu.settings.app.bluetooth.BluetoothDefaultListener;
import de.audi.tghu.settings.app.bluetooth.DeviceAddressProfileMap;
import de.audi.tghu.settings.app.bluetooth.commands.BluetoothCommand;
import org.dsi.ifc.bluetooth.TranslateElement;

public class ConnectAvrcpTarget2Command
extends BluetoothCommand {
    private String btDeviceAddress;
    private int tries;

    public ConnectAvrcpTarget2Command(BluetoothApplication bluetoothApplication, LogChannel logChannel, String string) {
        super(bluetoothApplication, logChannel);
        this.btDeviceAddress = string;
    }

    public String toString() {
        return this.getClass().getName();
    }

    public void execute() {
        this.logger.log(10000000, 721760, (Object)this.btDeviceAddress);
        this.btApp.connectBTService(this.btDeviceAddress, 262144);
    }

    public void updateTranslate(TranslateElement[] translateElementArray, int n) {
        ((BluetoothDefaultListener)this.defaultListener).updateTranslateWithoutCheckingAudio(translateElementArray, n);
    }

    public void responseConnectService(String string, String string2, int n, int n2) {
        this.logger.log(10000000, 721761, (Object)string, (Object)string2, (long)n2);
        this.btApp.setActiveLocalBondingProcess(false);
        switch (n2) {
            case 0: {
                this.logger.log(10000000, 721762);
                break;
            }
            default: {
                this.logger.log(10000000, 721763);
                DeviceAddressProfileMap deviceAddressProfileMap = this.btApp.getDeviceAddressProfileMap();
                if (++this.tries < 3 && deviceAddressProfileMap.isAudioSourceConnected(this.btDeviceAddress) && !deviceAddressProfileMap.isAvrcpTargetConnected(this.btDeviceAddress)) {
                    this.execute();
                    return;
                }
            }
        }
        this.getCommandList().commandFinished();
    }

    public static void createConnectAvrcpTarget2Cmd(BluetoothApplication bluetoothApplication, LogChannel logChannel, String string) {
        logChannel.log(10000000, 721764);
        ConnectAvrcpTarget2Command connectAvrcpTarget2Command = new ConnectAvrcpTarget2Command(bluetoothApplication, logChannel, string);
        CommandList commandList = new CommandList(bluetoothApplication.getCmdListManager());
        commandList.add(connectAvrcpTarget2Command);
        bluetoothApplication.getCmdListManager().setActiveCommandList(commandList);
    }
}

