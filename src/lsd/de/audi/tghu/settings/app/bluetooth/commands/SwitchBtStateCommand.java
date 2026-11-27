/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.settings.app.bluetooth.commands;

import de.audi.atip.log.LogChannel;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.commandlist.CommandList;
import de.audi.tghu.settings.app.ModelAccess;
import de.audi.tghu.settings.app.SettingsModelBank;
import de.audi.tghu.settings.app.bluetooth.BluetoothApplication;
import de.audi.tghu.settings.app.bluetooth.commands.BluetoothCommand;

public class SwitchBtStateCommand
extends BluetoothCommand
implements TimerListener {
    private static final int TIMER_VALUE = 120000;
    private Timer timer;
    private int state;
    private boolean responseReceived = false;

    public SwitchBtStateCommand(BluetoothApplication bluetoothApplication, LogChannel logChannel, int n) {
        super(bluetoothApplication, logChannel);
        this.state = n;
    }

    public String toString() {
        return this.getClass().getName();
    }

    public void execute() {
        this.logger.log(10000000, 721753);
        this.btApp.switchBTState(this.state);
        this.timer = new Timer(120000L, true, this);
        this.timer.start();
    }

    public void responseSwitchBTState(int n) {
        this.timer.cancel();
        this.setResponseReceived();
        this.logger.log(10000000, 721754, (long)n);
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        this.logger.log(10000000, 721755);
        settingsModelBank.bluetoothMainCursorposChoice.setStatus(1);
        settingsModelBank.btDisableCancelInquiryChoice.setValue(0);
        this.commandList.commandFinished();
    }

    private synchronized void setResponseReceived() {
        this.responseReceived = true;
    }

    private synchronized boolean isResponseReceived() {
        return this.responseReceived;
    }

    public static void createSwitchBtCmd(BluetoothApplication bluetoothApplication, LogChannel logChannel, int n) {
        SwitchBtStateCommand switchBtStateCommand = new SwitchBtStateCommand(bluetoothApplication, logChannel, n);
        CommandList commandList = new CommandList(bluetoothApplication.getCmdListManager());
        commandList.add(switchBtStateCommand);
        bluetoothApplication.getCmdListManager().setActiveCommandList(commandList);
    }

    public void cancelTimer(Timer timer) {
        this.logger.log(10000000, 721756);
    }

    public void fireTimer(Timer timer) {
        this.logger.log(10000000, 721757);
        if (!this.isResponseReceived()) {
            this.logger.log(10000000, 721758);
            SettingsModelBank settingsModelBank = ModelAccess.getModels();
            settingsModelBank.bluetoothMainCursorposChoice.setStatus(1);
            settingsModelBank.btDisableCancelInquiryChoice.setValue(0);
            this.commandList.commandFinished();
        } else {
            this.logger.log(10000000, 721759);
        }
    }
}

