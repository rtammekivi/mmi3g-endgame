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
import de.audi.tghu.settings.app.bluetooth.commands.PasskeyCommand;
import org.dsi.ifc.bluetooth.DiscoveredDevice;
import org.dsi.ifc.bluetooth.PasskeyStateStruct;

public class InquiryCommand
extends PasskeyCommand {
    private int filter;
    private boolean waitForPairingResult = false;
    private boolean inquiryFinished = false;
    private boolean externalPairingFinished = false;
    private int numberOfDevices;
    private int result;
    private boolean alreadyAborted = false;
    private boolean passkeyWasSent = false;
    private boolean pairingRequested = false;
    private boolean waitForAbortedInquiry = false;
    private boolean abortInquiryFinished = false;

    private InquiryCommand(BluetoothApplication bluetoothApplication, int n, LogChannel logChannel) {
        super(bluetoothApplication, logChannel);
        this.filter = n;
    }

    public void setPasskeyWasSent() {
        this.logger.log(10000000, "[InquiryCommand#setPasskeyWasSent] Called.");
        this.passkeyWasSent = true;
    }

    public void abort() {
        if (this.alreadyAborted) {
            this.logger.log(10000000, "[InquiryCommand#abort] Command was already aborted, do nothing.");
            return;
        }
        this.alreadyAborted = true;
        super.abort();
        if (!this.passkeyWasSent) {
            if (this.pairingRequested) {
                this.logger.log(10000000, "[InquiryCommand#abort] Passkey was not sent yet, reject passkey request.");
                this.btApp.rejectExternalBonding("", this.btApp.getCurrentDeviceAddress());
            } else {
                this.logger.log(10000000, "[InquiryCommand#abort] Do not reject passkey, because there is no pairing request of Pres Ctrl.");
            }
        } else {
            this.logger.log(10000000, "[InquiryCommand#abort] Do not reject passkey request, because HMI did already sent the passkey.");
        }
        this.logger.log(10000000, 721859);
        this.btApp.abortInquiry();
        this.waitForAbortedInquiry = true;
        this.logger.log(10000000, 721860);
        this.btApp.continueReconnect();
    }

    public void pairingAbortedDuringInquiry() {
        this.logger.log(10000000, 721861);
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        this.btApp.rejectExternalBonding(settingsModelBank.btPinSpeller.getText(), this.btApp.getCurrentDeviceAddress());
    }

    public void execute() {
        this.logger.log(10000000, 721862);
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        settingsModelBank.btProfileNameLabel.setText("");
        this.btApp.getInquiryManager().searchForDevices(this.filter);
        settingsModelBank.bluetoothMainCursorposChoice.setValue(2);
        switch (this.filter) {
            case 1: {
                settingsModelBank.btBondingMainSetCursorPosChoice.setValue(1);
                break;
            }
            case 2: {
                settingsModelBank.btBondingMainSetCursorPosChoice.setValue(2);
                break;
            }
            case 4: {
                settingsModelBank.btBondingMainSetCursorPosChoice.setValue(3);
                break;
            }
            default: {
                settingsModelBank.btBondingMainSetCursorPosChoice.setValue(0);
            }
        }
    }

    public String toString() {
        return this.getClass().getName();
    }

    public void responsePasskeyResponse(String string, String string2, int n) {
        this.logger.log(10000000, 721863, (long)n);
        this.passkeyWasSent = false;
        this.pairingRequested = false;
        this.externalPairingFinished();
        super.responsePasskeyResponse(string, string2, n);
        if (this.waitForPairingResult && this.isInquiryFinished()) {
            this.logger.log(10000000, 721864);
            this.responseInquiry(this.numberOfDevices, this.result);
        }
    }

    protected void handleResultOk(String string, String string2) {
        this.logger.log(10000000, 721865);
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        ModelAccess.setBtSearchStateChoiceToWaiting2();
        ModelAccess.setBtExternalUpgradeStateChoiceToOk4();
        this.logger.log(10000000, 721866);
    }

    protected void handleErrorGeneral() {
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        this.logger.log(10000000, 721867);
        ModelAccess.setBtSearchStateChoiceToWaiting2();
        settingsModelBank.btConnectionErrorChoice.setValue(1);
        ModelAccess.setBtExternalUpgradeStateChoiceToError2();
    }

    protected void handleErrorPairingGeneral() {
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        this.logger.log(10000000, 721868);
        ModelAccess.setBtSearchStateChoiceToWaiting2();
        settingsModelBank.btConnectionErrorChoice.setValue(1);
        ModelAccess.setBtExternalUpgradeStateChoiceToError2();
    }

    protected void handleErrorPairingTimeout() {
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        this.logger.log(10000000, 721869);
        ModelAccess.setBtSearchStateChoiceToWaiting2();
        settingsModelBank.btConnectionErrorChoice.setValue(2);
        ModelAccess.setBtExternalUpgradeStateChoiceToError2();
    }

    protected void handleErrorServiceNotSupported() {
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        this.logger.log(10000000, 721870);
        ModelAccess.setBtSearchStateChoiceToWaiting2();
        settingsModelBank.btConnectionErrorChoice.setValue(0);
        ModelAccess.setBtExternalUpgradeStateChoiceToError2();
    }

    protected void handleErrorWrongPasskey() {
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        this.logger.log(10000000, 721871);
        ModelAccess.setBtSearchStateChoiceToWaiting2();
        settingsModelBank.btConnectionErrorChoice.setValue(3);
        ModelAccess.setBtExternalUpgradeStateChoiceToError2();
    }

    public void updateDiscoveredDevices(DiscoveredDevice discoveredDevice, int n) {
        this.logger.log(10000000, 721872);
        this.btApp.getInquiryManager().updateDiscoveredDevice(discoveredDevice);
    }

    public void responseInquiry(int n, int n2) {
        this.logger.log(10000000, 721873);
        this.numberOfDevices = n;
        this.result = n2;
        this.inquiryFinished();
        if (this.waitForPairingResult && !this.isExternalPairingFinished()) {
            this.logger.log(10000000, 721874);
            return;
        }
        if (this.waitForAbortedInquiry && !this.isInquiryAbortionFinished()) {
            this.logger.log(10000000, "[InquiryCommand#responseInquiry] Wait for the reponse of inquiry abortion.");
            return;
        }
        this.btApp.getInquiryManager().responseInquiry(n, n2);
        this.getCommandList().commandFinished();
    }

    public void updatePasskeyState(PasskeyStateStruct passkeyStateStruct, int n) {
        if (n == 1) {
            this.pairingRequested = true;
            this.logger.log(10000000, 721875, (Object)passkeyStateStruct);
            if (passkeyStateStruct.getBtPasskeyState() != 2 && passkeyStateStruct.getBtPasskeyState() != 1) {
                this.logger.log(10000000, 721876);
                this.btApp.getHmiApp().removePopup(110001);
                return;
            }
            if ((passkeyStateStruct.getBtPasskeyState() == 2 || passkeyStateStruct.getBtPasskeyState() == 1) && this.filter == 0) {
                this.logger.log(10000000, 721877);
                SettingsModelBank settingsModelBank = ModelAccess.getModels();
                this.btApp.getPasskeyHelper().limitPinSpellerLength(passkeyStateStruct);
                if (passkeyStateStruct.getBtPasskeyState() == 2) {
                    this.updatePasskeyStateDisplayPasskey(passkeyStateStruct);
                } else if (passkeyStateStruct.getBtPasskeyState() == 1) {
                    this.updatePasskeyStateWaitingForPasskey(passkeyStateStruct);
                }
                ModelAccess.setBtSearchStateChoiceToError();
            } else {
                this.logger.log(10000000, 721878);
                this.btApp.rejectExternalBonding(passkeyStateStruct.btPasskey, passkeyStateStruct.btDeviceAddress);
            }
        } else {
            this.logger.log(100000, 721879, (long)n);
        }
    }

    public void responseAbortInquiry(int n) {
        this.logger.log(100000, 721880, (long)n);
        this.inquiryAbortionFinished();
        if (this.isInquiryFinished()) {
            this.logger.log(10000000, "[InquiryCommand#responseAbortInquiry] Inquiry is aborted and inquiry was finished too.");
            this.responseInquiry(this.numberOfDevices, this.result);
        }
    }

    private synchronized void inquiryAbortionFinished() {
        this.abortInquiryFinished = true;
    }

    private synchronized boolean isInquiryAbortionFinished() {
        return this.abortInquiryFinished;
    }

    private synchronized void inquiryFinished() {
        this.inquiryFinished = true;
    }

    private synchronized void externalPairingFinished() {
        this.externalPairingFinished = true;
    }

    private synchronized boolean isInquiryFinished() {
        return this.inquiryFinished;
    }

    private synchronized boolean isExternalPairingFinished() {
        return this.externalPairingFinished;
    }

    public void waitForPairingResult() {
        this.waitForPairingResult = true;
        this.externalPairingFinished = false;
    }

    private void updatePasskeyStateWaitingForPasskey(PasskeyStateStruct passkeyStateStruct) {
        this.logger.log(10000000, 721881, (Object)passkeyStateStruct.btDeviceName, (Object)passkeyStateStruct.btPasskey);
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        ModelAccess.setBtDeviceLabel(passkeyStateStruct.btDeviceName, passkeyStateStruct.btDeviceAddress);
        settingsModelBank.btConnectionCodeLabel.setText(BluetoothHelper.formatPin(passkeyStateStruct.getBtPasskey()));
        settingsModelBank.btPinSpeller.setText(passkeyStateStruct.getBtPasskey());
        this.logger.log(10000000, 721882);
        this.btApp.setCurrentDeviceAddress(passkeyStateStruct.btDeviceAddress);
        settingsModelBank.btBondingCodeChoice.setValue(1);
        settingsModelBank.btPinSpeller.setStatus(1);
    }

    private void updatePasskeyStateDisplayPasskey(PasskeyStateStruct passkeyStateStruct) {
        this.logger.log(10000000, 721883, (Object)passkeyStateStruct.btDeviceName, (Object)passkeyStateStruct.btPasskey);
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        ModelAccess.setBtDeviceLabel(passkeyStateStruct.btDeviceName, passkeyStateStruct.btDeviceAddress);
        settingsModelBank.btConnectionCodeLabel.setText(BluetoothHelper.formatPin(passkeyStateStruct.getBtPasskey()));
        settingsModelBank.btPinSpeller.setText(passkeyStateStruct.getBtPasskey());
        this.logger.log(10000000, 721884);
        settingsModelBank.btPinSpeller.setText(passkeyStateStruct.getBtPasskey());
        this.btApp.setCurrentDeviceAddress(passkeyStateStruct.btDeviceAddress);
        settingsModelBank.btBondingCodeChoice.setValue(0);
        settingsModelBank.btPinSpeller.setStatus(1);
    }

    public static void createInquiryCmd(BluetoothApplication bluetoothApplication, int n, LogChannel logChannel) {
        InquiryCommand inquiryCommand = new InquiryCommand(bluetoothApplication, n, logChannel);
        CommandList commandList = new CommandList(bluetoothApplication.getCmdListManager());
        commandList.add(inquiryCommand);
        bluetoothApplication.getCmdListManager().setActiveCommandList(commandList);
    }
}

