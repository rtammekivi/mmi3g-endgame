/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.settings.app.bluetooth.commands;

import de.audi.atip.hmi.model.ListModel;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.settings.app.ModelAccess;
import de.audi.tghu.settings.app.SettingsModelBank;
import de.audi.tghu.settings.app.bluetooth.BluetoothApplication;
import de.audi.tghu.settings.app.bluetooth.BluetoothHelper;
import de.audi.tghu.settings.app.bluetooth.DiscoveredDeviceRow;
import de.audi.tghu.settings.app.bluetooth.commands.InquiryCommand;
import org.dsi.ifc.bluetooth.DiscoveredDevice;

public class InquiryManager {
    private LogChannel logCh;
    private BluetoothApplication blueApp;
    private int profileFilter = 0;

    public InquiryManager(BluetoothApplication bluetoothApplication, LogChannel logChannel) {
        this.logCh = logChannel;
        this.blueApp = bluetoothApplication;
    }

    public int getProfileFilter() {
        return this.profileFilter;
    }

    public void setProfileFilter(int n) {
        this.profileFilter = n;
    }

    void searchForDevices(int n) {
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        settingsModelBank.btHideCancelChoice.setValue(0);
        this.setProfileFilter(n);
        settingsModelBank.btSearchList.clear();
        ModelAccess.setBtSearchStateChoiceToWaiting();
        settingsModelBank.btSearchButton.fireEvent(0);
        boolean bl = this.blueApp.getReconnectState().isReconnecting();
        this.logCh.log(10000000, 721707, bl);
        if (bl) {
            this.logCh.log(10000000, 721708);
            this.blueApp.abortReconnect();
        }
        this.blueApp.searchForBTDevices();
    }

    public void createSearchCmcdList(int n) {
        InquiryCommand.createInquiryCmd(this.blueApp, n, this.logCh);
    }

    public void abortInquiry() {
        this.logCh.log(10000000, 721709);
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        settingsModelBank.btSearchCancelButton.fireEvent(0);
        ModelAccess.setBtSearchStateChoiceToWaiting();
        this.logCh.log(10000000, 721710);
    }

    public void updateDiscoveredDevice(DiscoveredDevice discoveredDevice) {
        this.logCh.log(10000000, 721711, (Object)discoveredDevice);
        this.removeExistingEntryInDiscoveredList(discoveredDevice);
        if (this.supportsSpecifiedProfile(discoveredDevice)) {
            this.putIntoSearchList(discoveredDevice);
        }
        this.blueApp.getItemManager().enableDisableDevicesInSearchList();
    }

    private void putIntoSearchList(DiscoveredDevice discoveredDevice) {
        this.logCh.log(10000000, 721712, (Object)discoveredDevice.deviceName);
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        ListModel listModel = (ListModel)settingsModelBank.btSearchList;
        for (int i = 0; i < discoveredDevice.ServiceList.length; ++i) {
            this.logCh.log(10000000, 721713, (long)discoveredDevice.ServiceList[i]);
        }
        DiscoveredDeviceRow discoveredDeviceRow = new DiscoveredDeviceRow(discoveredDevice, 1);
        listModel.addRow(discoveredDeviceRow.getCells());
    }

    private boolean removeExistingEntryInDiscoveredList(DiscoveredDevice discoveredDevice) {
        this.logCh.log(10000000, 721714, (Object)discoveredDevice.deviceName);
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        ListModel listModel = (ListModel)settingsModelBank.btSearchList;
        int n = listModel.getLength();
        for (int i = 0; i < n; ++i) {
            TextListCell textListCell = (TextListCell)listModel.getCell(i, 2);
            if (textListCell.getText().equals(discoveredDevice.deviceAddress)) {
                this.logCh.log(10000000, 721715, (Object)discoveredDevice.deviceName);
                listModel.removeRow(i);
                return true;
            }
        }
        return false;
    }

    private boolean supportsSpecifiedProfile(DiscoveredDevice discoveredDevice) {
        this.logCh.log(10000000, 721716);
        if (discoveredDevice.getServiceList().length == 0) {
            this.logCh.log(10000000, 721717);
            return false;
        }
        int n = this.getProfileFilter();
        switch (n) {
            case 0: {
                this.logCh.log(10000000, 721718, (Object)discoveredDevice.deviceName);
                this.logCh.log(10000000, 721719);
                return BluetoothHelper.filterProfile(discoveredDevice, discoveredDevice.getServiceList(), BluetoothHelper.getAllDevicesFilter(), this.blueApp.getItemManager().getAllowedProfilesInHmi());
            }
            case 2: {
                this.logCh.log(10000000, 721720, (Object)discoveredDevice.deviceName);
                return BluetoothHelper.filterProfile(discoveredDevice, discoveredDevice.getServiceList(), BluetoothHelper.getAudioDevicesFilter(), this.blueApp.getItemManager().getAllowedProfilesInHmi());
            }
            case 1: {
                this.logCh.log(10000000, 721721, (Object)discoveredDevice.deviceName);
                return BluetoothHelper.filterProfile(discoveredDevice, discoveredDevice.getServiceList(), BluetoothHelper.getMobileDevicesFilter(), this.blueApp.getItemManager().getAllowedProfilesInHmi());
            }
            case 3: {
                this.logCh.log(10000000, 721722, (Object)discoveredDevice.deviceName);
                return BluetoothHelper.filterProfile(discoveredDevice, discoveredDevice.getServiceList(), BluetoothHelper.getAudioAccessoryDevicesFilter(), this.blueApp.getItemManager().getAllowedProfilesInHmi());
            }
            case 4: {
                this.logCh.log(10000000, 721723, (Object)discoveredDevice.deviceName);
                return BluetoothHelper.filterProfile(discoveredDevice, discoveredDevice.getServiceList(), BluetoothHelper.getMobileAccessoryDevicesFilter(), this.blueApp.getItemManager().getAllowedProfilesInHmi());
            }
        }
        this.logCh.log(10000, 721724, (long)n);
        return false;
    }

    public void responseInquiry(int n, int n2) {
        this.logCh.log(10000000, 721725, (long)n, (long)n2);
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        if (n > 0) {
            if (settingsModelBank.btSearchList.getLength() > 0) {
                ModelAccess.setBtSearchStateChoiceToOk2();
                this.logCh.log(10000000, 721726);
            } else {
                this.logCh.log(10000000, 721727);
                ModelAccess.setBtSearchStateChoiceToOk();
                this.logCh.log(10000000, 721728);
                this.blueApp.continueReconnect();
            }
        } else {
            this.logCh.log(10000000, 721729);
            ModelAccess.setBtSearchStateChoiceToOk();
        }
    }
}

