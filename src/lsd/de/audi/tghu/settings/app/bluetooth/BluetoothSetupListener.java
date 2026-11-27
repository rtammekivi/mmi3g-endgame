/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.settings.app.bluetooth;

import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.hmi.model.ChoiceListener;
import de.audi.atip.hmi.model.ListListener;
import de.audi.atip.hmi.model.SpellerListener;
import de.audi.atip.log.LogChannel;
import de.audi.atip.sysapp.SysApp;
import de.audi.tghu.commandlist.CommandList;
import de.audi.tghu.settings.app.ModelAccess;
import de.audi.tghu.settings.app.SettingsModelBank;
import de.audi.tghu.settings.app.bluetooth.BluetoothApplication;
import de.audi.tghu.settings.app.bluetooth.BluetoothHMIApplication;
import de.audi.tghu.settings.app.bluetooth.BluetoothHelper;
import de.audi.tghu.settings.app.bluetooth.DiscoveredDeviceRow;
import de.audi.tghu.settings.app.bluetooth.ProfileInfo;
import de.audi.tghu.settings.app.bluetooth.ProfileRow;
import de.audi.tghu.settings.app.bluetooth.TrustedDeviceRow;
import de.audi.tghu.settings.app.bluetooth.TrustedProfileRow;
import de.audi.tghu.settings.app.bluetooth.commands.ConnectAudioSourceCommand;
import de.audi.tghu.settings.app.bluetooth.commands.DisconnectAudioSourceCommand;
import de.audi.tghu.settings.app.bluetooth.commands.DisconnectCommand;
import de.audi.tghu.settings.app.bluetooth.commands.ExternalConnectCommand;
import de.audi.tghu.settings.app.bluetooth.commands.ExternalUpgradeCommand;
import de.audi.tghu.settings.app.bluetooth.commands.InquiryCommand;
import de.audi.tghu.settings.app.bluetooth.commands.LocalConnectCommand;
import de.audi.tghu.settings.app.bluetooth.commands.SwitchBtStateCommand;
import java.util.ArrayList;
import java.util.Collections;
import java.util.Iterator;
import java.util.List;

public class BluetoothSetupListener
implements ChoiceListener,
ButtonListener,
SpellerListener,
ListListener {
    private LogChannel logger = null;
    private SettingsModelBank models;
    private BluetoothApplication btApp;
    private BluetoothHMIApplication hmiApp;
    private SysApp sysApp;

    public BluetoothSetupListener(LogChannel logChannel, BluetoothApplication bluetoothApplication, BluetoothHMIApplication bluetoothHMIApplication, SysApp sysApp) {
        this.logger = logChannel;
        this.btApp = bluetoothApplication;
        this.sysApp = sysApp;
        this.hmiApp = bluetoothHMIApplication;
        this.models = ModelAccess.getModels();
        this.logger = logChannel;
        this.start();
        this.logger.log(10000000, 721368);
    }

    BluetoothApplication getBtApp() {
        return this.btApp;
    }

    private void start() {
        this.models.btDeleteAllDevicesButton.setButtonListener(this);
        this.models.btPinTextfield.setButtonListener(this);
        this.models.btPinSpeller.setMaxLength(64);
        this.models.btPinSpeller.setSpellerListener(this);
        this.models.btConTrustedDeviceButton.setButtonListener(this);
        this.models.btDisconTrustedDeviceButton.setButtonListener(this);
        this.models.btDeleteOneDeviceButton.setButtonListener(this);
        this.models.btDeleteDeviceButton.setButtonListener(this);
        this.models.btCancelConnectButton.setButtonListener(this);
        this.models.btDisconnectDeviceButton.setButtonListener(this);
        this.models.btDeleteProfilesMoreButton.setButtonListener(this);
        this.models.btNameTextfield.setButtonListener(this);
        this.models.btNameSpeller.setSpellerListener(this);
        this.models.btNameSpeller.setMaxLength(20);
        this.models.btNameSpeller.setMinLength(1);
        this.models.btSearchList.setListListener(this);
        this.models.btSearchList.setMaxColumns(7);
        this.models.btSearchList.setMaxRows(20);
        this.models.btSearchButton.setButtonListener(this);
        this.models.btAudioSearchButton.setButtonListener(this);
        this.models.btMobileSearchButton.setButtonListener(this);
        this.models.btSearchAudioAccessoryButton.setButtonListener(this);
        this.models.btSearchMobileAccessoryButton.setButtonListener(this);
        this.models.btSearchCancelButton.setButtonListener(this);
        this.models.btSearchCancel2Button.setButtonListener(this);
        this.models.btPinAcceptButton.setButtonListener(this);
        this.models.btDontAcceptPinButton.setButtonListener(this);
        this.models.btDeviceList.setListListener(this);
        this.models.btDeviceList.setMaxColumns(8);
        this.models.btDeviceList.setMaxRows(20);
        this.models.btProfileList.setListListener(this);
        this.models.btProfileList.setMaxColumns(5);
        this.models.btProfileList.setMaxRows(20);
        this.models.btTrustedProfilesList.setListListener(this);
        this.models.btTrustedProfilesList.setMaxColumns(6);
        this.models.btTrustedProfilesList.setMaxRows(20);
        this.models.btConnectExtDeviceButton.setButtonListener(this);
        this.models.btNotConnectExtDeviceButton.setButtonListener(this);
        this.models.btSwitchBTStateChoice.setChoiceListener(this);
        this.models.btCancelBondingButton.setButtonListener(this);
        this.models.btDiscoverabilityChoice.setChoiceListener(this);
        this.models.btSimapModeButton.setButtonListener(this);
        this.models.btHandsFreeModeButton.setButtonListener(this);
        this.models.btSwitchEntyStateChoice.setValue(0);
        this.models.btExitSyncChoice.setStatus(1);
        this.models.btExitSyncChoice.setValue(1);
        this.models.btExitToApplicationChoice.setValue(-1);
        this.models.btSearchProgressChoice.setStatus(0);
        this.models.btGreyOutDeleteAllDevicesChoice.setValue(1);
        this.models.btProfileNameLabel.setText("");
        int n = this.btApp.getStorage().getDiscoverabilityActive();
        this.logger.log(10000, "[BluetoothSetupListener#start] AUTO discoverability is restored from persistence and set in HMI: %1", (long)n);
        this.models.btDiscoverabilityChoice.setValue(n);
        BluetoothHelper.checkNadAndPhoneApplication();
    }

    public void stop() {
        this.logger = null;
        this.btApp = null;
    }

    public void itemSelected(int n, int n2, int n3) {
        this.logger.log(10000000, 721370);
        switch (n) {
            case 110025: {
                this.trustedDeviceListSelected(n2);
                break;
            }
            case 110075: {
                this.trustedProfileListSelected(n2);
                break;
            }
            case 110064: {
                this.searchListSelected(n2);
                break;
            }
            case 110061: {
                this.profileListSelected(n2);
                break;
            }
            case 110043: {
                this.logger.log(10000000, 721371, (long)n2);
                this.btApp.accessibleModeSelectedInHMI(n2);
                break;
            }
            case 110073: {
                this.switchBTState(n2);
                break;
            }
            default: {
                this.logger.log(10000, 721372, (long)n);
            }
        }
    }

    public void itemReleased(int n, int n2, int n3) {
    }

    private void switchBTState(int n) {
        this.logger.log(10000000, 721373, (long)n);
        switch (n) {
            case 0: {
                this.models.btSwitchBTStateChoice.setValue(0);
                this.btApp.setAccessibleMode(3);
                this.models.bluetoothMainCursorposChoice.setStatus(0);
                this.logger.log(10000000, 721374);
                SwitchBtStateCommand.createSwitchBtCmd(this.btApp, this.logger, 3);
                this.btApp.btStateChanged(1);
                break;
            }
            case 1: {
                this.models.btSwitchBTStateChoice.setValue(1);
                this.models.bluetoothMainCursorposChoice.setStatus(0);
                this.logger.log(10000000, 721375);
                SwitchBtStateCommand.createSwitchBtCmd(this.btApp, this.logger, 2);
                break;
            }
            default: {
                this.logger.log(10000, 721376);
            }
        }
    }

    private void profileListSelected(int n) {
        this.logger.log(10000000, 721377, (long)n);
        ProfileRow profileRow = new ProfileRow();
        this.models.btProfileList.getRow(n, profileRow.getCells());
        int n2 = profileRow.getProfile();
        this.logger.log(10000000, 721378, (long)n2);
        if (!profileRow.isEnabled()) {
            this.logger.log(10000000, 721379);
            return;
        }
        ModelAccess.deleteHistoryForSpeedScreen();
        this.models.btProfileList.fireEvent(0);
        this.btApp.setActiveLocalBondingProcess(true);
        if (n2 == 1024) {
            this.logger.log(10000000, 721380);
            ConnectAudioSourceCommand.createConnectAudioSourceCmd(this.btApp, this.logger, this.btApp.getCurrentDeviceAddress());
        } else {
            LocalConnectCommand.createLocalConnectCmd(this.btApp, this.logger, n2, this.btApp.getCurrentDeviceAddress());
        }
    }

    private void trustedProfileListSelected(int n) {
        this.logger.log(10000000, 721381, (long)n);
        TrustedProfileRow trustedProfileRow = new TrustedProfileRow();
        this.models.btTrustedProfilesList.getRow(n, trustedProfileRow.getCells());
        if (!trustedProfileRow.isEnabled()) {
            this.logger.log(10000000, 721382, (Object)BluetoothHelper.getProfileName(trustedProfileRow.getProfile()));
            return;
        }
        int n2 = -1;
        if (trustedProfileRow.getConnectionState() == 0) {
            n2 = 2;
            this.btApp.setCurrentProfileInfo(new ProfileInfo(trustedProfileRow.getProfile(), n2));
            this.logger.log(10000000, 721383);
            this.logger.log(10000000, 721384, (Object)this.btApp.getCurrentDeviceName(), (Object)BluetoothHelper.getProfileName(trustedProfileRow.getProfile()));
            this.models.btConDisconDeviceChoice.setValue(1);
            this.models.btTrustedProfilesList.fireEvent(0);
        } else {
            n2 = 1;
            this.btApp.setCurrentProfileInfo(new ProfileInfo(trustedProfileRow.getProfile(), n2));
            this.logger.log(10000000, 721385);
            this.logger.log(10000000, 721384, (Object)this.btApp.getCurrentDeviceName(), (Object)BluetoothHelper.getProfileName(trustedProfileRow.getProfile()));
            this.models.btConDisconDeviceChoice.setValue(0);
            ModelAccess.setBtConnectStateChoiceToWaiting();
            ModelAccess.deleteHistoryForSpeedScreen();
            this.models.btTrustedProfilesList.fireEvent(0);
            int n3 = this.btApp.getCurrentProfileInfo().getProfile();
            String string = this.btApp.getCurrentDeviceAddress();
            if (n3 == 1024) {
                ConnectAudioSourceCommand.createConnectAudioSourceCmd(this.btApp, this.logger, string);
            } else {
                LocalConnectCommand.createLocalConnectCmd(this.btApp, this.logger, n3, string);
            }
        }
    }

    private void trustedDeviceListSelected(int n) {
        this.logger.log(10000000, 721386, (long)n);
        TrustedDeviceRow trustedDeviceRow = new TrustedDeviceRow();
        this.models.btDeviceList.getRow(n, trustedDeviceRow.getCells());
        if (!trustedDeviceRow.isEnabled()) {
            this.logger.log(10000000, 721387, (Object)trustedDeviceRow.getDeviceName());
            return;
        }
        this.btApp.setCurrentDeviceAddress(trustedDeviceRow.getDeviceAddress());
        this.btApp.setCurrentTrustedDeviceAddress(trustedDeviceRow.getDeviceAddress());
        this.btApp.setCurrentDeviceName(trustedDeviceRow.getDeviceName());
        ModelAccess.setBtDeviceLabel(trustedDeviceRow.getDeviceName(), "");
        this.models.btTrustedProfilesList.clear();
        if (this.btApp.getDeviceAddressProfileMap().isHandset(trustedDeviceRow.getDeviceAddress())) {
            this.logger.log(10000000, 721388);
            this.models.btDisableConnectDisconnectChoice.setValue(3);
            this.models.btDeviceHasProfilesChoice.setValue(1);
            this.models.btDeviceList.fireEvent(0);
            return;
        }
        this.models.btDisableConnectDisconnectChoice.setValue(0);
        List list = this.btApp.getDeviceAddressProfileMap().getAllowedProfiles(trustedDeviceRow.getDeviceAddress());
        if (list == null || list.size() == 0) {
            this.logger.log(10000000, 721389);
            this.models.btDisableConnectDisconnectChoice.setValue(3);
            this.models.btDeviceHasProfilesChoice.setValue(1);
            this.models.btDeviceList.fireEvent(0);
            return;
        }
        int n2 = list.size();
        this.logger.log(10000000, 721390, (Object)trustedDeviceRow.getDeviceName());
        Iterator iterator = list.iterator();
        ProfileInfo profileInfo = null;
        int n3 = -1;
        int n4 = -1;
        while (iterator.hasNext()) {
            profileInfo = (ProfileInfo)iterator.next();
            int n5 = BluetoothHelper.getProfileNameAsInt(profileInfo.getProfile());
            String string = BluetoothHelper.getProfileName(profileInfo.getProfile());
            if (profileInfo.getProfile() == 1024) {
                if (this.btApp.getDeviceAddressProfileMap().isAudioSourceConnected(trustedDeviceRow.getDeviceAddress()) && this.btApp.getDeviceAddressProfileMap().isAvrcpTargetConnected(trustedDeviceRow.getDeviceAddress())) {
                    n3 = 0;
                    n4 = 1;
                } else {
                    n3 = 1;
                    n4 = 0;
                }
            } else if (profileInfo.getServiceActive() == 2) {
                n3 = 0;
                n4 = 1;
                this.logger.log(10000000, 721391, (Object)string, (Object)trustedDeviceRow.getDeviceName());
            } else {
                n3 = 1;
                n4 = 0;
                this.logger.log(10000000, 721392, (Object)string, (Object)trustedDeviceRow.getDeviceName());
            }
            TrustedProfileRow trustedProfileRow = new TrustedProfileRow(n5, n4, n3, profileInfo.getProfile());
            this.models.btTrustedProfilesList.addRow(trustedProfileRow.getCells());
        }
        this.models.btDeviceHasProfilesChoice.setValue(2);
        this.btApp.getItemManager().enableDisableProfilesInTrustedProfileList();
        this.models.btDeviceList.fireEvent(0);
    }

    private void searchListSelected(int n) {
        this.logger.log(10000000, 721393, (long)n);
        this.models.btPinSpeller.setStatus(1);
        DiscoveredDeviceRow discoveredDeviceRow = new DiscoveredDeviceRow();
        this.models.btSearchList.getRow(n, discoveredDeviceRow.getCells());
        this.logger.log(10000000, 721394, (Object)discoveredDeviceRow.getDeviceName());
        if (!discoveredDeviceRow.isEnabled()) {
            this.logger.log(10000000, 721395, (Object)discoveredDeviceRow.getDeviceName());
            return;
        }
        ModelAccess.setBtDeviceLabel(discoveredDeviceRow.getDeviceName(), "");
        this.btApp.setCurrentDeviceAddress(discoveredDeviceRow.getDeviceAddress());
        this.btApp.setCurrentDeviceName(discoveredDeviceRow.getDeviceName());
        int[] nArray = discoveredDeviceRow.getServiceList();
        java.util.List arrayList = new ArrayList(10);
        int n2;
        for (n2 = 0; n2 < nArray.length; ++n2) {
            arrayList.add(new ProfileInfo(nArray[n2], 0));
        }
        Collections.sort(arrayList, this.btApp.getProfileSorter());
        this.logger.log(10000000, 721396, (Object)discoveredDeviceRow.getDeviceName());
        this.models.btProfileList.clear();
        n2 = -1;
        ProfileRow profileRow = null;
        for (int i = 0; i < arrayList.size(); ++i) {
            int n3 = ((ProfileInfo)arrayList.get(i)).getProfile();
            n2 = BluetoothHelper.getProfileNameAsInt(n3);
            profileRow = new ProfileRow(BluetoothHelper.getIconForProfile(n3), n2, 1, n3);
            this.models.btProfileList.addRow(profileRow.getCells());
        }
        this.models.btDeviceHasProfilesChoice.setValue(2);
        ModelAccess.setBtBondingStateChoiceToWaiting();
        this.models.btSearchList.fireEvent(0);
        this.btApp.getItemManager().enableDisableProfilesInProfileList();
    }

    public void keyTyped(int n) {
        this.logger.log(10000000, 721397);
        switch (n) {
            case 110048: {
                this.logger.log(10000000, 721398);
                this.models.btHandsFreeModeButton.fireEvent(0);
                break;
            }
            case 110071: {
                this.logger.log(10000000, 721399);
                this.btApp.setSimapBonding(true);
                this.models.btPinSpeller.setStatus(1);
                ExternalUpgradeCommand.createExternalUpgradeCmd(this.btApp, this.logger, 4, this.btApp.getCurrentDeviceAddress());
                this.models.btExternalUpgradeStateChoiceChoice.setValue(0);
                this.models.btExternalUpgradeStateChoiceChoice.setStatus(0);
                this.models.btSimapModeButton.fireEvent(0);
                break;
            }
            case 110019: {
                this.deleteAllDevices();
                break;
            }
            case 110144: {
                this.logger.log(10000000, 721400);
                this.models.btPinSpeller.setText("");
                ModelAccess.createHistoryForSpeedScreen();
                this.models.btDontAcceptPinButton.fireEvent(0);
                break;
            }
            case 110058: {
                this.logger.log(10000000, 721401);
                this.models.btPinTextfield.fireEvent(0);
                break;
            }
            case 110059: {
                this.logger.log(10000000, 721402);
                ModelAccess.createHistoryForSpeedScreen();
                this.btPinEntered();
                break;
            }
            case 110040: {
                this.logger.log(10000000, 721403);
                this.connectDisconnectDeviceTriggered();
                this.models.btDisconTrustedDeviceButton.fireEvent(0);
                break;
            }
            case 110012: {
                this.logger.log(10000000, 721404);
                this.connectDisconnectDeviceTriggered();
                this.models.btConTrustedDeviceButton.fireEvent(0);
                break;
            }
            case 110009: {
                this.logger.log(10000000, 721405, (Object)this.btApp.getCurrentDeviceName());
                this.btApp.cancelConnect(this.btApp.getCurrentDeviceAddress());
                this.models.btCancelConnectButton.fireEvent(0);
                break;
            }
            case 110022: {
                this.logger.log(10000000, 721406, (Object)this.btApp.getCurrentDeviceName());
                this.models.btDeleteOneDeviceButton.fireEvent(0);
                break;
            }
            case 110023: {
                this.logger.log(10000000, 721406, (Object)this.btApp.getCurrentDeviceName());
                this.models.btDeleteProfilesMoreButton.fireEvent(0);
                break;
            }
            case 110021: {
                this.logger.log(10000000, 721407, (Object)this.btApp.getCurrentDeviceName());
                this.models.btDeleteStateChoice.setValue(0);
                this.models.btDeleteStateChoice.setStatus(0);
                this.models.btDeleteDeviceButton.fireEvent(0);
                this.btApp.removeAuthentication(this.btApp.getCurrentDeviceAddress());
                break;
            }
            case 110066: {
                this.logger.log(10000000, 721408);
                this.btApp.getInquiryManager().abortInquiry();
                break;
            }
            case 110067: {
                this.logger.log(10000000, 721408);
                this.btApp.abortInquiry();
                this.models.btHideCancelChoice.setValue(1);
                this.logger.log(10000000, 721409);
                this.btApp.continueReconnect();
                break;
            }
            case 110008: {
                this.logger.log(10000000, 721410, (Object)this.btApp.getCurrentDeviceAddress(), (Object)this.btApp.getCurrentDeviceName());
                this.btApp.cancelConnect(this.btApp.getCurrentDeviceAddress());
                ModelAccess.setBtSearchStateChoiceToOk3();
                this.models.btCancelBondingButton.fireEvent(0);
                break;
            }
            case 110063: {
                this.logger.log(10000000, 721411);
                this.btApp.getInquiryManager().createSearchCmcdList(0);
                break;
            }
            case 110054: {
                this.logger.log(10000000, 721412);
                this.btApp.getInquiryManager().createSearchCmcdList(1);
                break;
            }
            case 110003: {
                this.logger.log(10000000, 721413);
                this.btApp.getInquiryManager().createSearchCmcdList(2);
                break;
            }
            case 110065: {
                this.logger.log(10000000, 721414);
                this.btApp.getInquiryManager().createSearchCmcdList(3);
                break;
            }
            case 110068: {
                this.logger.log(10000000, 721415);
                this.btApp.getInquiryManager().createSearchCmcdList(4);
                break;
            }
            case 110055: {
                this.logger.log(10000000, 721416);
                this.models.btNameSpeller.setText(this.models.btNameTextfield.getText1());
                this.models.btNameTextfield.fireEvent(0);
                break;
            }
            case 110056:
                this.logger.log(10000000, 721417);
                String string = this.models.btNameSpeller.getText();
                this.btApp.setUserFriendlyName(string);
                this.models.btNameTextfield.setText1(string);
                this.models.btNameSpeller.fireEvent(0);
                break;
            case 110060:
                String string2 = this.models.btConnectionCodeLabel.getText();
                String string3 = this.btApp.getCurrentDeviceAddress();
                this.logger.log(10000000, 721418, (Object)string2);
                ModelAccess.createHistoryForSpeedScreen();
                this.models.btPinAcceptButton.fireEvent(0);
                this.btApp.sendPasskey(BluetoothHelper.removeSpaces(string2), string3);
                break;
            case 110041:
                this.logger.log(10000000, 721419, (Object)this.btApp.getCurrentDeviceName());
                this.models.btDisconnectStateChoice.setValue(0);
                this.models.btDisconnectStateChoice.setStatus(0);
                this.models.btDisconnectDeviceButton.fireEvent(0);
                int n2 = this.btApp.getCurrentProfileInfo().getProfile();
                if (n2 == 1024) {
                    DisconnectAudioSourceCommand.createDisconnectAudioSourceCmd(this.btApp, this.btApp.getCurrentDeviceAddress(), this.logger);
                    break;
                }
                DisconnectCommand.createDisconnectCmd(this.btApp, this.btApp.getCurrentDeviceAddress(), n2, this.logger);
                break;
            case 110014:
                this.logger.log(10000000, 721420);
                CommandList commandList = this.btApp.getCmdListManager().getActiveCommandList();
                if (commandList != null && commandList.getCurrentCommand() != null && commandList.getCurrentCommand().getClass().equals(de.audi.tghu.settings.app.bluetooth.commands.InquiryCommand.class)) {
                    this.logger.log(10000000, 721421);
                    ((InquiryCommand)commandList.getCurrentCommand()).waitForPairingResult();
                } else {
                    ExternalConnectCommand.createExternalConnectCmd(this.btApp, this.btApp.getCurrentDeviceAddress(), this.logger);
                }
                ModelAccess.setBtBondingStateChoiceToOk();
                ModelAccess.setBtExternalUpgradeChoiceToOk();
                this.logger.log(10000000, 721422);
                this.hmiApp.removePopup(110001);
                this.models.btPinSpeller.setText("");
                this.models.btPinSpeller.setStatus(1);
                this.models.btSwitchEntyStateChoice.setValue(1);
                ModelAccess.deleteHistoryForSpeedScreen();
                this.models.btConnectExtDeviceButton.fireEvent(0);
                break;
            case 110057: {
                this.logger.log(10000000, 721423);
                this.logger.log(10000000, 721424);
                this.hmiApp.removePopup(110001);
                ModelAccess.setBtSearchStateChoiceToWaiting();
                this.btApp.rejectExternalBonding(this.models.btPinSpeller.getText(), this.btApp.getCurrentDeviceAddress());
                break;
            }
            default: {
                this.logger.log(10000, 721425, (long)n);
            }
        }
    }

    private void btPinEntered() {
        String string = this.models.btPinSpeller.getText();
        this.models.btConnectionCodeLabel.setText(BluetoothHelper.formatPin(string));
        if (this.btApp.isActiveLocalBondingProcess()) {
            this.logger.log(10000000, 721426);
            this.models.btPinSpeller.setStatus(1);
            this.models.btPinSpeller.fireEvent(0);
        } else {
            this.logger.log(10000000, 721427);
            int n = this.models.btBondingCodeChoice.getValue();
            if (n == 0) {
                this.logger.log(10000000, 721428);
                this.models.btPinSpeller.setStatus(1);
                this.models.btPinSpeller.fireEvent(0);
            } else {
                this.logger.log(10000000, 721429);
                this.models.btPinSpeller.setStatus(0);
            }
        }
        this.btApp.sendPasskey(string, this.btApp.getCurrentDeviceAddress());
        CommandList commandList = this.btApp.getCmdListManager().getActiveCommandList();
        if (commandList != null && commandList.getCurrentCommand() != null) {
            if (commandList.getCurrentCommand().toString().equals((de.audi.tghu.settings.app.bluetooth.commands.InquiryCommand.class).getName())) {
                this.logger.log(10000000, "[BluetoothApplication#btPinEntered] Current command: '%1'", (Object)commandList.getCurrentCommand());
                InquiryCommand inquiryCommand = (InquiryCommand)commandList.getCurrentCommand();
                inquiryCommand.setPasskeyWasSent();
            }
        } else {
            this.logger.log(10000000, "[BluetoothApplication#btPinEntered] No active command present, do nothing!");
        }
    }

    private void deleteAllDevices() {
        this.logger.log(10000000, 721430);
        this.models.btDeleteAllStateChoice.setValue(0);
        this.models.btDeleteAllStateChoice.setStatus(0);
        this.models.btDeleteAllDevicesButton.fireEvent(0);
        this.btApp.removeAuthentication("0x00");
    }

    private void connectDisconnectDeviceTriggered() {
        this.logger.log(10000000, 721431, (Object)this.btApp.getCurrentDeviceName());
        int n = this.btApp.getCurrentProfileInfo().getServiceActive();
        if (n == 2) {
            this.logger.log(10000000, 721432);
            this.models.btConDisconDeviceChoice.setValue(1);
        } else {
            this.logger.log(10000000, 721433);
            this.models.btConDisconDeviceChoice.setValue(0);
            ModelAccess.setBtConnectStateChoiceToWaiting();
            int n2 = this.btApp.getCurrentProfileInfo().getProfile();
            String string = this.btApp.getCurrentDeviceAddress();
            if (n2 == 1024) {
                ConnectAudioSourceCommand.createConnectAudioSourceCmd(this.btApp, this.logger, string);
            } else {
                LocalConnectCommand.createLocalConnectCmd(this.btApp, this.logger, n2, string);
            }
        }
    }

    public void keyPressed(int n) {
        this.logger.log(10000000, 721434);
    }

    public void keyReleased(int n) {
        this.logger.log(10000000, 721435);
    }

    public void itemFocused(int n, int n2, int n3) {
        this.logger.log(10000000, 721436, (long)n, (long)n2);
    }

    public void textChanged(int n, String string) {
    }

    public void commandPressed(int n, int n2) {
    }

}

