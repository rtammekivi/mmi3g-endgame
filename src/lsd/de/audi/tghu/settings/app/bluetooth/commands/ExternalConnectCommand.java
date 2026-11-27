/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.settings.app.bluetooth.commands;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.commandlist.CommandList;
import de.audi.tghu.settings.app.ModelAccess;
import de.audi.tghu.settings.app.SettingsModelBank;
import de.audi.tghu.settings.app.bluetooth.BluetoothApplication;
import de.audi.tghu.settings.app.bluetooth.BluetoothConstants;
import de.audi.tghu.settings.app.bluetooth.BluetoothHelper;
import de.audi.tghu.settings.app.bluetooth.DeviceAddressProfileMap;
import de.audi.tghu.settings.app.bluetooth.ProfileInfo;
import de.audi.tghu.settings.app.bluetooth.commands.ConnectAudioSource2Command;
import de.audi.tghu.settings.app.bluetooth.commands.ConnectAvrcpTarget2Command;
import de.audi.tghu.settings.app.bluetooth.commands.PasskeyCommand;
import java.util.List;
import org.dsi.ifc.bluetooth.PasskeyStateStruct;
import org.dsi.ifc.bluetooth.TranslateElement;

public class ExternalConnectCommand
extends PasskeyCommand {
    private String deviceAddress;
    private String profileName;
    private boolean exitModelAlreadySet = false;

    private ExternalConnectCommand(BluetoothApplication bluetoothApplication, String string, LogChannel logChannel) {
        super(bluetoothApplication, logChannel);
        this.deviceAddress = string;
    }

    public String toString() {
        return this.getClass().getName();
    }

    public void execute() {
        this.logger.log(10000000, 721774);
        this.setExitModel(-1);
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        settingsModelBank.btProfileNameLabel.setText("");
    }

    public void abort() {
        super.abort();
        this.logger.log(10000000, 721775);
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        ModelAccess.setBtBondingStateChoiceToError();
        this.btApp.rejectExternalBonding(settingsModelBank.btPinSpeller.getText(), this.deviceAddress);
        this.commandList.commandFinished();
    }

    public void updatePasskeyState(PasskeyStateStruct passkeyStateStruct, int n) {
        if (n == 1) {
            this.logger.log(10000000, 721776, (Object)passkeyStateStruct);
        } else {
            this.logger.log(100000, 721777, (long)n);
        }
    }

    public void updateTranslate(TranslateElement[] translateElementArray, int n) {
        if (n == 1) {
            this.logger.log(10000000, 721778);
            for (int i = 0; i < translateElementArray.length; ++i) {
                this.logger.log(10000000, 721779, (Object)this.deviceAddress, (Object)translateElementArray[i].deviceAddress, (long)translateElementArray[i].getServiceActive());
                if (!(translateElementArray[i].getDeviceAddress() == null || !translateElementArray[i].getDeviceAddress().equals(this.deviceAddress) || translateElementArray[i].getServiceActive() != 2)) {
                    this.logger.log(10000000, 721780, this.exitModelAlreadySet);
                    if (!(this.btApp.getDeviceAddressProfileMap().isConnected(this.deviceAddress, translateElementArray[i].getServiceType()) || this.exitModelAlreadySet)) {
                        int n2 = translateElementArray[i].getServiceType();
                        this.profileName = BluetoothHelper.getProfileName(n2);
                        this.logger.log(10000000, 721781, (Object)this.profileName);
                        this.setExitModel(n2);
                        if (n2 == 1024) {
                            this.logger.log(10000000, 721782);
                            ConnectAvrcpTarget2Command.createConnectAvrcpTarget2Cmd(this.btApp, this.logger, this.deviceAddress);
                            continue;
                        }
                        if (n2 == 262144) {
                            this.logger.log(10000000, 721783);
                            ConnectAudioSource2Command.createConnectAudioSource2Cmd(this.btApp, this.logger, this.deviceAddress);
                        }
                    }
                }
            }
            this.defaultListener.updateTranslate(translateElementArray, n);
        } else {
            this.logger.log(100000, 721784, (long)n);
        }
    }

    public void responsePasskeyResponse(String string, String string2, int n) {
        this.logger.log(10000000, 721785, (long)n);
        super.responsePasskeyResponse(string, string2, n);
        this.commandList.commandFinished();
    }

    private void setExitModel(int n) {
        this.logger.log(10000000, 721786, (long)n);
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        if ((n & BluetoothConstants.BT_ALLOWED_PROFILES_EXTERNAL_CONNECTED_SCREEN) == n) {
            this.logger.log(10000000, 721787, (long)n);
            settingsModelBank.btProfileNameLabel.setText(BluetoothHelper.getProfileNameFromHMIService(n, this.btApp.getHmiApp()));
            this.exitModelAlreadySet = true;
        } else {
            this.logger.log(10000000, 721788, (long)n);
        }
        if (n == 16 || n == 8 || n == 2 || n == 4) {
            this.logger.log(10000000, 721789);
            settingsModelBank.btExitToApplicationChoice.setValue(1);
        } else if (n == -1) {
            this.logger.log(10000000, 721790);
            settingsModelBank.btExitToApplicationChoice.setValue(-1);
        } else {
            this.logger.log(10000000, 721791);
            settingsModelBank.btExitToApplicationChoice.setValue(0);
        }
    }

    protected void handleResultOk(String string, String string2) {
        this.logger.log(10000000, 721792, (Object)string2, (Object)string);
        this.checkProfilesAfterSuccessfulConnection(string, string2);
    }

    private void checkProfilesAfterSuccessfulConnection(String string, String string2) {
        this.logger.log(10000000, 721793, (Object)string2, (Object)string);
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        DeviceAddressProfileMap deviceAddressProfileMap = this.btApp.getDeviceAddressProfileMap();
        List list = deviceAddressProfileMap.getProfiles(string);
        boolean bl = false;
        boolean bl2 = false;
        if (list == null || list.size() == 0) {
            this.logger.log(10000000, 721794, (Object)string2, (Object)string);
        } else {
            int n = list.size();
            ProfileInfo profileInfo = null;
            int n2 = -1;
            for (int i = 0; i < n; ++i) {
                profileInfo = (ProfileInfo)list.get(i);
                n2 = profileInfo.getProfile();
                this.logger.log(10000000, 721795, (Object)string2, (long)n2);
                if (n2 == 2 && profileInfo.getServiceActive() == 2) {
                    bl = true;
                    this.logger.log(10000000, 721796, (Object)string2);
                    continue;
                }
                if (n2 == 4) {
                    bl2 = true;
                    this.logger.log(10000000, 721797, (Object)string2);
                }
            }
        }
        if (bl && bl2) {
            settingsModelBank.btHandsFreeSimapChoice.setValue(1);
            ModelAccess.setBtBondingStateChoiceToOk2();
            this.logger.log(10000000, 721798);
        } else {
            settingsModelBank.btHandsFreeSimapChoice.setValue(0);
            ModelAccess.setBtBondingStateChoiceToOk2();
            this.logger.log(10000000, 721799);
        }
    }

    public static void createExternalConnectCmd(BluetoothApplication bluetoothApplication, String string, LogChannel logChannel) {
        logChannel.log(10000000, 721800);
        ExternalConnectCommand externalConnectCommand = new ExternalConnectCommand(bluetoothApplication, string, logChannel);
        CommandList commandList = new CommandList(bluetoothApplication.getCmdListManager());
        commandList.add(externalConnectCommand);
        bluetoothApplication.getCmdListManager().setActiveCommandList(commandList);
    }
}

