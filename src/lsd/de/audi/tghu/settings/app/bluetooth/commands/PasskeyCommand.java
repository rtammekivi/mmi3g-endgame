/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.settings.app.bluetooth.commands;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.settings.app.ModelAccess;
import de.audi.tghu.settings.app.SettingsModelBank;
import de.audi.tghu.settings.app.bluetooth.BluetoothApplication;
import de.audi.tghu.settings.app.bluetooth.commands.BluetoothCommand;

public abstract class PasskeyCommand
extends BluetoothCommand {
    public PasskeyCommand(BluetoothApplication bluetoothApplication, LogChannel logChannel) {
        super(bluetoothApplication, logChannel);
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        settingsModelBank.btPinSpeller.setStatus(1);
    }

    public void responsePasskeyResponse(String string, String string2, int n) {
        this.logger.log(10000000, 721765, (long)n);
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        switch (n) {
            case 0: {
                this.handleResultOk(string, string2);
                break;
            }
            case 1: {
                this.logger.log(10000000, 721766);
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
                this.logger.log(10000000, 721767);
            }
        }
    }

    protected abstract void handleResultOk(String var1, String var2);

    protected void handleResultAborted() {
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        this.logger.log(10000000, 721768);
        settingsModelBank.btConnectionErrorChoice.setValue(1);
        ModelAccess.setBtBondingStateChoiceToError();
    }

    protected void handleErrorGeneral() {
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        this.logger.log(10000000, 721769);
        settingsModelBank.btConnectionErrorChoice.setValue(1);
        ModelAccess.setBtBondingStateChoiceToError();
    }

    protected void handleErrorPairingGeneral() {
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        this.logger.log(10000000, 721770);
        settingsModelBank.btConnectionErrorChoice.setValue(1);
        ModelAccess.setBtBondingStateChoiceToError();
    }

    protected void handleErrorPairingTimeout() {
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        this.logger.log(10000000, 721771);
        settingsModelBank.btConnectionErrorChoice.setValue(2);
        ModelAccess.setBtBondingStateChoiceToError();
    }

    protected void handleErrorServiceNotSupported() {
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        this.logger.log(10000000, 721772);
        settingsModelBank.btConnectionErrorChoice.setValue(0);
        ModelAccess.setBtBondingStateChoiceToError();
    }

    protected void handleErrorWrongPasskey() {
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        this.logger.log(10000000, 721773);
        settingsModelBank.btConnectionErrorChoice.setValue(3);
        ModelAccess.setBtBondingStateChoiceToError();
    }
}

