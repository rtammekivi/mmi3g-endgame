/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.settings.app.bluetooth;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.settings.app.ModelAccess;
import de.audi.tghu.settings.app.SettingsModelBank;
import de.audi.tghu.settings.app.bluetooth.BluetoothApplication;
import de.audi.tghu.settings.app.bluetooth.BluetoothHelper;
import de.audi.tghu.settings.app.bluetooth.DiscoveredDeviceRow;
import de.audi.tghu.settings.app.bluetooth.ProfileInfo;
import de.audi.tghu.settings.app.bluetooth.ProfileRow;
import de.audi.tghu.settings.app.bluetooth.TrustedDeviceRow;
import de.audi.tghu.settings.app.bluetooth.TrustedProfileRow;
import de.audi.tghu.settings.app.bluetooth.commands.DisconnectAudioSourceCommand;
import de.audi.tghu.settings.app.bluetooth.commands.DisconnectCommand;
import de.audi.tghu.settings.app.bluetooth.commands.SetSdpRecordCommand;
import java.util.List;

public class BluetoothItemManager {
    private static final int[] PHONE_FILTER = new int[]{2, 4, 8, 16};
    private static final int[] SIMAP_HFP_FILTER = new int[]{2, 4};
    private static final int[] HANDSET_FILTER = new int[]{16};
    private static final int ALLOWED_PROFILES = 0x1FFFFF;
    private int allowedSdpRecord;
    private int allowedProfilesInHmi;
    private boolean updateSupportedBTProfilesAlreadyCalled = false;
    private LogChannel logCh;
    private BluetoothApplication btApp;

    BluetoothItemManager(BluetoothApplication bluetoothApplication, LogChannel logChannel) {
        this.logCh = logChannel;
        this.btApp = bluetoothApplication;
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        this.allowedProfilesInHmi = 0x1FFFFF;
        this.allowedSdpRecord = 0x1FFFFF;
    }

    void enableProfilesForHmi(int[] nArray) {
        this.logCh.log(10000000, 721540, (Object)BluetoothHelper.intArrayToString(nArray));
        for (int i = 0; i < nArray.length; ++i) {
            this.allowedProfilesInHmi = this.allowedProfilesInHmi | nArray[i];
        }
        this.updateLists();
    }

    void disableProfilesForHmiWithoutDisconnecting(int[] nArray) {
        this.logCh.log(10000000, 721541, (Object)BluetoothHelper.intArrayToString(nArray));
        for (int i = 0; i < nArray.length; ++i) {
            this.allowedProfilesInHmi = this.allowedProfilesInHmi & (~nArray[i]);
        }
        this.updateLists();
    }

    void disableProfilesForHmi(int[] nArray) {
        this.logCh.log(10000000, 721542, (Object)BluetoothHelper.intArrayToString(nArray));
        for (int i = 0; i < nArray.length; ++i) {
            this.allowedProfilesInHmi = this.allowedProfilesInHmi & (~nArray[i]);
        }
        this.updateLists();
        this.disconnectProfiles(nArray);
    }

    private void disconnectProfiles(int[] nArray) {
        for (int i = 0; i < nArray.length; ++i) {
            List list = this.btApp.getDeviceAddressProfileMap().isProfileConnected(nArray[i]);
            this.logCh.log(10000000, 721543, (Object)list, (long)nArray[i]);
            for (int j = 0; j < list.size(); ++j) {
                String string = (String)list.get(j);
                this.logCh.log(10000000, 721544, (Object)string, (long)nArray[i]);
                if (nArray[i] == 1024) {
                    DisconnectAudioSourceCommand.createDisconnectAudioSourceCmd(this.btApp, string, this.logCh);
                    continue;
                }
                if (nArray[i] == 4 && this.btApp.getDeviceAddressProfileMap().isHandset(string)) {
                    this.logCh.log(10000000, 721545);
                    continue;
                }
                DisconnectCommand.createDisconnectCmd(this.btApp, string, nArray[i], this.logCh);
            }
        }
    }

    void updateSDPRecord(int n, int n2) {
        this.logCh.log(10000000, 721546, (Object)Integer.toBinaryString(this.allowedSdpRecord), (Object)Integer.toBinaryString(n), (Object)Integer.toBinaryString(n2));
        if (n == 0 && n2 == 0) {
            this.logCh.log(10000000, 721547);
            return;
        }
        this.allowedSdpRecord = this.allowedSdpRecord | n;
        this.allowedSdpRecord = this.allowedSdpRecord & (~n2);
        SetSdpRecordCommand.createSetSdpRecordCmd(this.btApp, this.logCh, this.allowedSdpRecord);
    }

    private void updateLists() {
        this.enableDisableDevicesInSearchList();
        this.enableDisableProfilesInProfileList();
        this.enableDisableProfilesInTrustedProfileList();
    }

    public int getAllowedProfilesForSdp() {
        return this.allowedSdpRecord;
    }

    public int getAllowedProfilesInHmi() {
        return this.allowedProfilesInHmi;
    }

    String getAllowedProfilesInHmiAsBinaryString() {
        return Integer.toBinaryString(this.allowedProfilesInHmi);
    }

    String getAllowedProfilesForSdpAsBinaryString() {
        return Integer.toBinaryString(this.allowedSdpRecord);
    }

    public void updateSupportedBTProfiles(long l) {
        if (this.updateSupportedBTProfilesAlreadyCalled) {
            this.logCh.log(10000000, "[BluetoothItemManager#updateSupportedBTProfiles] Ignore this call, only accepted once by HMI!");
            return;
        }
        this.updateSupportedBTProfilesAlreadyCalled = true;
        this.logCh.log(10000000, "[BluetoothItemManager#updateSupportedBTProfiles] Called, BT-CTRL supports following profiles: %1", (Object)Long.toBinaryString(l));
        this.logCh.log(10000000, "[BluetoothItemManager#updateSupportedBTProfiles] Update allowed profiles in HMI, current bit mask: %1", (Object)Integer.toBinaryString(this.allowedProfilesInHmi));
        this.allowedProfilesInHmi = this.allowedProfilesInHmi & (int)l;
        this.logCh.log(10000000, "[BluetoothItemManager#updateSupportedBTProfiles] New bit mask of allowed profiles in HMI, bit mask: %1", (Object)Integer.toBinaryString(this.allowedProfilesInHmi));
        if (BluetoothHelper.isAmiActivated()) {
            this.logCh.log(10000000, "[BluetoothItemManager#updateSupportedBTProfiles] AMI activated, activate Audio profiles.");
            l |= 0x400L;
            l |= 0x40000L;
            this.allowedProfilesInHmi = this.allowedProfilesInHmi | 0x400 | 0x40000;
        } else {
            this.logCh.log(10000000, "[BluetoothItemManager#updateSupportedBTProfiles] AMI deactivated, deactivate Audio profiles.");
            l &= 0xFFFFFFFFFFFFFBFFL;
            l &= 0xFFFFFFFFFFFBFFFFL;
        }
        if (BluetoothHelper.isHfpActivated()) {
            this.logCh.log(10000000, "[BluetoothItemManager#updateSupportedBTProfiles] HFP diagnosis flag activated, activate HFP profiles.");
            l |= 2L;
            l |= 0x100000L;
        } else {
            this.logCh.log(10000000, "[BluetoothItemManager#updateSupportedBTProfiles] HFP diagnosis flag NOT activated, deactivate HFP profiles.");
            l &= 0xFFFFFFFFFFFFFFFDL;
            l &= 0xFFFFFFFFFFEFFFFFL;
        }
        this.logCh.log(10000000, "[BluetoothItemManager#updateSupportedBTProfiles] New allowed profiles for SDP: %1", (Object)Long.toBinaryString(l));
        SetSdpRecordCommand.createSetSdpRecordCmd(this.btApp, this.logCh, l);
    }

    void enableDisableProfilesInProfileList() {
        this.logCh.log(10000000, 721551);
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        int n = settingsModelBank.btProfileList.getLength();
        ProfileRow profileRow = new ProfileRow();
        for (int i = 0; i < n; ++i) {
            settingsModelBank.btProfileList.getRow(i, profileRow.getCells());
            int n2 = profileRow.getProfile();
            if ((this.allowedProfilesInHmi & n2) == n2) {
                this.logCh.log(10000000, 721552, (long)n2);
                profileRow.setEnabled(true);
            } else {
                this.logCh.log(10000000, 721553, (long)n2);
                profileRow.setEnabled(false);
            }
            settingsModelBank.btProfileList.setRow(i, profileRow.getCells());
        }
    }

    void enableDisableProfilesInTrustedProfileList() {
        this.logCh.log(10000000, 721554);
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        String string = this.btApp.getCurrentDeviceAddress();
        List list = this.btApp.getDeviceAddressProfileMap().getAllowedProfiles(string);
        if (list != null && list.size() == 1) {
            ProfileInfo profileInfo = (ProfileInfo)list.get(0);
            boolean bl = false;
            boolean active = false;
            if ((this.allowedProfilesInHmi & profileInfo.getProfile()) == profileInfo.getProfile()) {
                bl = true;
            } else {
                bl = false;
            }
            if (profileInfo.getServiceActive() == 2) {
                active = true;
            } else {
                active = false;
            }
            BluetoothHelper.checkDisableDeviceConDisconProfileEnabled(false, active, bl);
        }
        int n2 = settingsModelBank.btTrustedProfilesList.getLength();
        TrustedProfileRow trustedProfileRow = new TrustedProfileRow();
        int n;
        for (n = 0; n < n2; ++n) {
            settingsModelBank.btTrustedProfilesList.getRow(n, trustedProfileRow.getCells());
            int n3 = trustedProfileRow.getProfile();
            this.logCh.log(10000000, 721555, (Object)Integer.toBinaryString(this.allowedProfilesInHmi), (Object)Integer.toBinaryString(n3));
            if ((this.allowedProfilesInHmi & n3) == n3) {
                this.logCh.log(10000000, 721556, (long)n3);
                trustedProfileRow.setEnabled(true);
            } else {
                this.logCh.log(10000000, 721557, (long)n3);
                trustedProfileRow.setEnabled(false);
            }
            settingsModelBank.btTrustedProfilesList.setRow(n, trustedProfileRow.getCells());
        }
    }

    public void enableDisableDevicesInSearchList() {
        this.logCh.log(10000000, 721558, (Object)Integer.toBinaryString(this.allowedProfilesInHmi));
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        int n = settingsModelBank.btSearchList.getLength();
        DiscoveredDeviceRow discoveredDeviceRow = new DiscoveredDeviceRow();
        for (int i = 0; i < n; ++i) {
            settingsModelBank.btSearchList.getRow(i, discoveredDeviceRow.getCells());
            boolean bl = BluetoothHelper.checkProfile(discoveredDeviceRow.getDeviceName(), discoveredDeviceRow.getServiceList(), this.allowedProfilesInHmi);
            if (bl) {
                this.logCh.log(10000000, 721559, (Object)discoveredDeviceRow.getDeviceName());
                discoveredDeviceRow.setEnabled(true);
                settingsModelBank.btSearchList.setRow(i, discoveredDeviceRow.getCells());
                continue;
            }
            this.logCh.log(10000000, 721560, (Object)discoveredDeviceRow.getDeviceName());
            discoveredDeviceRow.setEnabled(false);
            settingsModelBank.btSearchList.setRow(i, discoveredDeviceRow.getCells());
        }
    }

    void enablePhoneDevicesInSearchList() {
        this.logCh.log(10000000, 721561);
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        int n = settingsModelBank.btSearchList.getLength();
        DiscoveredDeviceRow discoveredDeviceRow = new DiscoveredDeviceRow();
        for (int i = 0; i < n; ++i) {
            settingsModelBank.btSearchList.getRow(i, discoveredDeviceRow.getCells());
            discoveredDeviceRow.setEnabled(true);
            settingsModelBank.btSearchList.setRow(i, discoveredDeviceRow.getCells());
            this.logCh.log(10000000, 721562, (Object)discoveredDeviceRow.getDeviceName());
        }
    }

    void disablePhoneDevicesInSearchList() {
        this.logCh.log(10000000, 721563);
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        int n = settingsModelBank.btSearchList.getLength();
        DiscoveredDeviceRow discoveredDeviceRow = new DiscoveredDeviceRow();
        for (int i = 0; i < n; ++i) {
            settingsModelBank.btSearchList.getRow(i, discoveredDeviceRow.getCells());
            boolean bl = BluetoothHelper.checkProfile(discoveredDeviceRow.getDeviceName(), discoveredDeviceRow.getServiceList(), PHONE_FILTER);
            if (bl) {
                this.logCh.log(10000000, 721564, (Object)discoveredDeviceRow.getDeviceName());
                discoveredDeviceRow.setEnabled(false);
                settingsModelBank.btSearchList.setRow(i, discoveredDeviceRow.getCells());
                continue;
            }
            this.logCh.log(10000000, 721565, (Object)discoveredDeviceRow.getDeviceName());
        }
    }

    boolean checkProfileMustFilteredOut(int n) {
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        if (settingsModelBank.btDisableSearchMobileChoice.getValue() == 1) {
            this.logCh.log(10000000, 721566, (long)n);
            return BluetoothHelper.checkProfile("", new int[]{n}, PHONE_FILTER);
        }
        return false;
    }

    void checkIsNotHandsetInTrustedProfileList() {
        this.logCh.log(10000000, 721567);
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        int n = settingsModelBank.btTrustedProfilesList.getLength();
        boolean bl = false;
        TrustedProfileRow trustedProfileRow = new TrustedProfileRow();
        for (int i = 0; i < n; ++i) {
            settingsModelBank.btTrustedProfilesList.getRow(i, trustedProfileRow.getCells());
            if (BluetoothHelper.checkProfile("", new int[]{trustedProfileRow.getProfile()}, HANDSET_FILTER)) {
                bl = true;
            }
        }
        if (bl) {
            this.logCh.log(10000000, 721568);
            settingsModelBank.btDisableConnectDisconnectChoice.setValue(3);
        } else {
            settingsModelBank.btDisableConnectDisconnectChoice.setValue(0);
        }
    }

    void checkSupportsSimapHfpInTrustedProfileList() {
        this.logCh.log(10000000, 721569);
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        TrustedProfileRow trustedProfileRow = new TrustedProfileRow();
        int n2 = settingsModelBank.btTrustedProfilesList.getLength();
        boolean bl = false;
        int n;
        for (n = 0; n < n2; ++n) {
            settingsModelBank.btTrustedProfilesList.getRow(n, trustedProfileRow.getCells());
            if (BluetoothHelper.checkProfile("", new int[]{trustedProfileRow.getProfile()}, SIMAP_HFP_FILTER)) {
                bl = true;
            }
        }
        if (bl) {
            for (n = 0; n < n2; ++n) {
                settingsModelBank.btTrustedProfilesList.getRow(n, trustedProfileRow.getCells());
                if (trustedProfileRow.getConnectionState() == 1) {
                    this.logCh.log(10000000, 721570, (long)trustedProfileRow.getProfile());
                    trustedProfileRow.setEnabled(false);
                    settingsModelBank.btTrustedProfilesList.setRow(n, trustedProfileRow.getCells());
                }
            }
        }
    }

    void checkConnectDisconnectDelete(boolean bl, boolean bl2) {
        this.logCh.log(10000000, 721571);
        BluetoothHelper.checkDisableDeviceConDiscon(bl, bl2);
    }

    void enablePhoneProfilesInProfileList() {
        this.logCh.log(10000000, 721572);
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        int n = settingsModelBank.btProfileList.getLength();
        ProfileRow profileRow = new ProfileRow();
        for (int i = 0; i < n; ++i) {
            settingsModelBank.btProfileList.getRow(i, profileRow.getCells());
            profileRow.setEnabled(true);
            settingsModelBank.btProfileList.setRow(i, profileRow.getCells());
            this.logCh.log(10000000, 721573, (long)profileRow.getProfile());
        }
    }

    void disablePhoneProfilesInProfileList() {
        this.logCh.log(10000000, 721574);
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        int n = settingsModelBank.btProfileList.getLength();
        ProfileRow profileRow = new ProfileRow();
        for (int i = 0; i < n; ++i) {
            settingsModelBank.btProfileList.getRow(i, profileRow.getCells());
            boolean bl = BluetoothHelper.checkProfile("", new int[]{profileRow.getProfile()}, PHONE_FILTER);
            if (bl) {
                this.logCh.log(10000000, 721575);
                profileRow.setEnabled(false);
                settingsModelBank.btProfileList.setRow(i, profileRow.getCells());
                continue;
            }
            this.logCh.log(10000000, 721576);
        }
    }

    void checkGreyOutDeleteAllDevicesAfterTrustedDevicesUpdate(boolean bl) {
        this.logCh.log(10000000, 721577, bl);
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        if (bl) {
            this.logCh.log(10000000, 721578);
            settingsModelBank.btGreyOutDeleteAllDevicesChoice.setValue(1);
        } else {
            this.logCh.log(10000000, 721579);
            settingsModelBank.btGreyOutDeleteAllDevicesChoice.setValue(0);
        }
    }

    boolean checkGreyOutDeleteAllDevicesAfterDeletingDevice() {
        this.logCh.log(10000000, 721580);
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        TrustedDeviceRow trustedDeviceRow = new TrustedDeviceRow();
        boolean bl = false;
        for (int i = 0; i < settingsModelBank.btDeviceList.getLength(); ++i) {
            settingsModelBank.btDeviceList.getRow(i, trustedDeviceRow.getCells());
            String string = trustedDeviceRow.getDeviceAddress();
            this.logCh.log(10000000, 721581, (Object)string);
            if (!this.btApp.getDeviceAddressProfileMap().isHandset(string)) {
                this.logCh.log(10000000, 721582, (Object)string);
                bl = true;
                continue;
            }
            this.logCh.log(10000000, 721583, (Object)string);
        }
        if (bl) {
            this.logCh.log(10000000, 721584);
            settingsModelBank.btGreyOutDeleteAllDevicesChoice.setValue(0);
        } else {
            this.logCh.log(10000000, 721585);
            settingsModelBank.btGreyOutDeleteAllDevicesChoice.setValue(1);
        }
        return bl;
    }
}

