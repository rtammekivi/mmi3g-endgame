/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.settings.app.bluetooth;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.model.BufferedListModel;
import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.hmi.modelaccess.SpellerModelApp;
import de.audi.atip.hmi.modelaccess.TextfieldModelApp;
import de.audi.atip.interapp.PhoneService;
import de.audi.atip.log.LogChannel;
import de.audi.atip.sysapp.SysConst;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.settings.app.ModelAccess;
import de.audi.tghu.settings.app.SettingsModelBank;
import de.audi.tghu.settings.app.bluetooth.BluetoothApplication;
import de.audi.tghu.settings.app.bluetooth.BluetoothHMIApplication;
import de.audi.tghu.settings.app.bluetooth.BluetoothHelper;
import de.audi.tghu.settings.app.bluetooth.BluetoothStorage;
import de.audi.tghu.settings.app.bluetooth.DeviceAddressProfileMap;
import de.audi.tghu.settings.app.bluetooth.TrustedDeviceRow;
import de.audi.tghu.settings.app.bluetooth.TrustedProfileRow;
import de.audi.tghu.settings.app.bluetooth.commands.ConnectAudioSource2Command;
import de.audi.tghu.settings.app.bluetooth.commands.ConnectAvrcpTarget2Command;
import de.audi.tghu.settings.app.bluetooth.commands.DisconnectAudioSourceCommand;
import de.audi.tghu.settings.app.bluetooth.commands.DisconnectAvrcpTargetCommand;
import java.io.File;
import java.util.HashMap;
import org.dsi.ifc.bluetooth.DSIBluetoothListener;
import org.dsi.ifc.bluetooth.DiscoveredDevice;
import org.dsi.ifc.bluetooth.MasterRoleRequestStruct;
import org.dsi.ifc.bluetooth.PasskeyStateStruct;
import org.dsi.ifc.bluetooth.RequestIncomingService;
import org.dsi.ifc.bluetooth.ServiceRequestStateStruct;
import org.dsi.ifc.bluetooth.TranslateElement;
import org.dsi.ifc.bluetooth.TrustedDevice;

public class BluetoothDefaultListener
implements DSIBluetoothListener,
TimerListener {
    private final int btPIN = 1234;
    private LogChannel logger;
    private BluetoothApplication btApp;
    private BluetoothHMIApplication hmiApp;
    private PhoneService phoneService;
    private HashMap audioProfileDevices;
    private HashMap avrcpProfileDevices;
    private Timer avrcpTimer;
    private String avrcpAddress;
    private int avrcpTries;

    public BluetoothDefaultListener(LogChannel logChannel, BluetoothApplication bluetoothApplication, BluetoothHMIApplication bluetoothHMIApplication) {
        this.btApp = bluetoothApplication;
        this.hmiApp = bluetoothHMIApplication;
        this.logger = logChannel;
        this.audioProfileDevices = new HashMap();
        this.avrcpProfileDevices = new HashMap();
        this.avrcpTimer = new Timer(5000L, true, this);
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        settingsModelBank.btPinTextfield.setText1("" + this.btPIN);
        settingsModelBank.btPinSpeller.setText("" + this.btPIN);
        this.logger.log(10000000, 721254);
        this.logger.log(10000000, 721255);
        this.updateBTState(1, 1);
    }

    public BluetoothHMIApplication getHmiApplication() {
        return this.hmiApp;
    }

    public void updateAccessibleMode(int n, int n2) {
        if (n2 == 1) {
            this.logger.log(10000000, 721256, (long)n);
            this.btApp.accessibleModeUpdated(n);
        } else {
            this.logger.log(100000, 721257, (long)n2);
        }
    }

    public void updateUserFriendlyName(String string, int n) {
        if (n == 1) {
            this.logger.log(10000000, 721258, (Object)string);
            SettingsModelBank settingsModelBank = ModelAccess.getModels();
            if (string.length() > 20) {
                string = string.substring(0, 20);
            }
            settingsModelBank.btNameTextfield.setText1(string);
            settingsModelBank.btNameSpeller.setText(string);
        } else {
            this.logger.log(100000, 721259, (long)n);
        }
    }

    public void stop() {
        this.avrcpTimer.cancel();
        this.btApp = null;
        this.logger = null;
    }

    public void responseDisconnectService(String string, int n, int n2) {
        this.logger.log(10000000, 721260, (Object)string, (long)n2);
    }

    int getBTPIN() {
        this.getClass();
        return 1234;
    }

    public void asyncException(int n, String string, int n2) {
        this.logger.log(10000, 721261, (long)n, (long)n2);
    }

    public void updateBTState(int n, int n2) {
        if (n2 == 1) {
            this.logger.log(10000000, 721262, (long)n);
            SettingsModelBank settingsModelBank = ModelAccess.getModels();
            switch (n) {
                case 0: {
                    settingsModelBank.btSwitchBTStateChoice.setValue(1);
                    this.btApp.btStateChanged(0);
                    settingsModelBank.btDisableAllBluetoothMenuitemsChoice.setValue(0);
                    break;
                }
                case 1: {
                    settingsModelBank.btSwitchBTStateChoice.setValue(0);
                    this.btApp.btStateChanged(1);
                    settingsModelBank.btDisableAllBluetoothMenuitemsChoice.setValue(0);
                    break;
                }
                case 5: {
                    settingsModelBank.btSwitchBTStateChoice.setValue(0);
                    this.btApp.btStateChanged(1);
                    settingsModelBank.btDisableAllBluetoothMenuitemsChoice.setValue(1);
                    break;
                }
                default: {
                    settingsModelBank.btDisableAllBluetoothMenuitemsChoice.setValue(0);
                    this.logger.log(10000, 721263, (long)n);
                }
            }
            this.btApp.getStatusLineManager().bluetoothStateChanged(n);
            this.btApp.getBtAccessibleHandler().btStateChanged();
        } else {
            this.logger.log(100000, 721266, (long)n2);
        }
    }

    public void updateDiscoveredDevices(DiscoveredDevice discoveredDevice, int n) {
        if (n == 1) {
            this.logger.log(10000000, 721267, (Object)discoveredDevice.deviceName);
            this.btApp.getInquiryManager().updateDiscoveredDevice(discoveredDevice);
        } else {
            this.logger.log(100000, 721268, (long)n);
        }
    }

    public void updateTranslateWithoutCheckingAudio(TranslateElement[] translateElementArray, int n) {
        if (n == 1) {
            this.logger.log(10000000, 721269);
            this.updateTranslate(translateElementArray, false);
        } else {
            this.logger.log(100000, 721270, (long)n);
        }
    }

    public void updateTranslate(TranslateElement[] translateElementArray, int n) {
        if (n == 1) {
            this.logger.log(10000000, 721271);
            this.updateTranslate(translateElementArray, false);
        } else {
            this.logger.log(100000, 721272, (long)n);
        }
    }

    public void updateTranslate(final TranslateElement[] array, final boolean b) {
        this.logger.log(10000000, 721273, b, array.length);
        final DeviceAddressProfileMap deviceAddressProfileMap = this.btApp.getDeviceAddressProfileMap();
        final String currentTrustedDeviceAddress = this.btApp.getCurrentTrustedDeviceAddress();
        final SettingsModelBank models = ModelAccess.getModels();
        final int length = models.btTrustedProfilesList.getLength();
        for (int i = 0; i < array.length; ++i) {
            this.logger.log(10000000, "[BluetoothDefaultListener#updateTranslate] Translate element: %1" + array[i]);
            if (b) {
                this.logger.log(10000000, 721274);
                this.checkAudioProfile(array[i].getDeviceAddress(), array[i].getServiceType(), array[i].getServiceActive());
            }
            if (!BluetoothHelper.isServiceTypeDisplayed(array[i].getServiceType())) {
                continue;
            }
            final boolean audioSourceConnected = array[i].getServiceType() == 1024 && array[i].getServiceActive() == 2 && !deviceAddressProfileMap.isAudioSourceConnected(array[i].getDeviceAddress());
            deviceAddressProfileMap.addProfile(array[i].getDeviceAddress(), array[i].getServiceType(), array[i].getServiceActive());
            if (audioSourceConnected) {
                this.avrcpAddress = array[i].getDeviceAddress();
                this.avrcpTries = 0;
                this.avrcpTimer.restart();
            }
            this.logger.log(10000000, 721275, array[i].getDeviceAddress(), array[i].getServiceType(), array[i].getServiceActive());
            if (array[i].getDeviceAddress().equals(currentTrustedDeviceAddress)) {
                this.logger.log(10000000, 721276, length);
                for (int j = 0; j < length; ++j) {
                    TrustedProfileRow trustedProfileRow = new TrustedProfileRow();
                    models.btTrustedProfilesList.getRow(j, trustedProfileRow.getCells());
                    final int profile = trustedProfileRow.getProfile();
                    this.logger.log(10000000, 721277, profile, array[i].getServiceType());
                    if (profile == 1024) {
                        if (deviceAddressProfileMap.isAudioSourceConnected(currentTrustedDeviceAddress) && deviceAddressProfileMap.isAvrcpTargetConnected(currentTrustedDeviceAddress)) {
                            trustedProfileRow.setConnectionState(0);
                            trustedProfileRow.setConnectedDisconnected(1);
                        }
                        else {
                            trustedProfileRow.setConnectionState(1);
                            trustedProfileRow.setConnectedDisconnected(0);
                        }
                    }
                    else if (array[i].getServiceType() == profile) {
                        if (array[i].getServiceActive() == 2) {
                            trustedProfileRow.setConnectionState(0);
                            trustedProfileRow.setConnectedDisconnected(1);
                        }
                        else {
                            trustedProfileRow.setConnectionState(1);
                            trustedProfileRow.setConnectedDisconnected(0);
                        }
                        this.logger.log(10000000, 721278, BluetoothHelper.getProfileName(array[i].getServiceType()), array[i].getServiceActive());
                        models.btTrustedProfilesList.setRow(j, trustedProfileRow.getCells());
                    }
                }
            }
            else {
                this.logger.log(10000000, 721279, this.btApp.getCurrentTrustedDeviceAddress());
            }
        }
        this.btApp.getItemManager().checkConnectDisconnectDelete(deviceAddressProfileMap.isHandset(this.btApp.getCurrentTrustedDeviceAddress()), deviceAddressProfileMap.isAtLeastOneProfileActive(this.btApp.getCurrentTrustedDeviceAddress()));
        this.logger.log(10000000, 721280);
        for (int length2 = models.btDeviceList.getLength(), k = 0; k < length2; ++k) {
            TrustedDeviceRow trustedDeviceRow = new TrustedDeviceRow();
            models.btDeviceList.getRow(k, trustedDeviceRow.getCells());
            this.checkEnableConnectedIconInTrustedList(trustedDeviceRow);
            models.btDeviceList.setRow(k, trustedDeviceRow.getCells());
        }
        this.btApp.getStatusLineManager().connectionStateChanged();
        this.btApp.getItemManager().enableDisableProfilesInTrustedProfileList();
    }

    public void fireTimer(Timer timer) {
        BluetoothApplication bluetoothApplication = this.btApp;
        LogChannel logChannel = this.logger;
        String string = this.avrcpAddress;
        if (bluetoothApplication == null || logChannel == null || string == null) {
            return;
        }
        DeviceAddressProfileMap deviceAddressProfileMap = bluetoothApplication.getDeviceAddressProfileMap();
        if (!deviceAddressProfileMap.isAudioSourceConnected(string) || deviceAddressProfileMap.isAvrcpTargetConnected(string) || !deviceAddressProfileMap.supportsProfile(string, 262144) || new File("/HBpersistence/a2dp_noavrcp").exists()) {
            return;
        }
        if (++this.avrcpTries < 3) {
            this.avrcpTimer.restart();
        }
        if (bluetoothApplication.getCmdListManager().getActiveCommandList() == null) {
            ConnectAvrcpTarget2Command.createConnectAvrcpTarget2Cmd(bluetoothApplication, logChannel, string);
        }
    }

    public void cancelTimer(Timer timer) {
    }

    private void checkAudioProfile(String string, int n, int n2) {
        this.logger.log(10000000, 721281, (Object)string, (Object)BluetoothHelper.getProfileName(n));
        DeviceAddressProfileMap deviceAddressProfileMap = this.btApp.getDeviceAddressProfileMap();
        if (n == 1024) {
            this.logger.log(10000000, 721282);
            if (n2 == 2) {
                if (this.audioProfileDevices.containsKey(string)) {
                    this.logger.log(10000000, 721283);
                } else {
                    this.logger.log(10000000, 721284);
                    if (deviceAddressProfileMap.supportsProfile(string, 262144)) {
                        this.logger.log(10000000, 721285);
                        this.audioProfileDevices.put(string, "");
                        ConnectAvrcpTarget2Command.createConnectAvrcpTarget2Cmd(this.btApp, this.logger, string);
                    } else {
                        this.logger.log(10000000, 721286);
                    }
                }
            } else if (this.audioProfileDevices.containsKey(string)) {
                this.logger.log(10000000, 721287);
                this.audioProfileDevices.remove(string);
                DisconnectAvrcpTargetCommand.createDisconnectAvrcpTargetCmd(this.btApp, string, this.logger);
            } else {
                this.logger.log(10000000, 721288);
            }
        } else if (n == 262144) {
            this.logger.log(10000000, 721289);
            if (n2 == 2) {
                if (this.avrcpProfileDevices.containsKey(string)) {
                    this.logger.log(10000000, 721290);
                } else {
                    this.logger.log(10000000, 721291);
                    if (deviceAddressProfileMap.supportsProfile(string, 1024)) {
                        this.logger.log(10000000, 721292);
                        this.avrcpProfileDevices.put(string, "");
                        ConnectAudioSource2Command.createConnectAudioSource2Cmd(this.btApp, this.logger, string);
                    } else {
                        this.logger.log(10000000, 721293);
                    }
                }
            } else if (this.avrcpProfileDevices.containsKey(string)) {
                this.logger.log(10000000, 721294);
                this.avrcpProfileDevices.remove(string);
                DisconnectAudioSourceCommand.createDisconnectAudioSourceCmd(this.btApp, string, this.logger);
            } else {
                this.logger.log(10000000, 721295);
            }
        }
    }

    private void checkEnableConnectedIconInTrustedList(TrustedDeviceRow trustedDeviceRow) {
        DeviceAddressProfileMap deviceAddressProfileMap = this.btApp.getDeviceAddressProfileMap();
        String string = trustedDeviceRow.getDeviceAddress();
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        if (deviceAddressProfileMap.isAtLeastOneProfileActive(string)) {
            this.logger.log(10000000, 721296, (Object)string);
            trustedDeviceRow.setConnected(0);
        } else {
            this.logger.log(10000000, 721297, (Object)string);
            trustedDeviceRow.setConnected(1);
        }
    }

    public void updateTrustedDevices(TrustedDevice[] trustedDeviceArray, int n) {
        if (n == 1) {
            this.logger.log(10000000, 721298, (long)trustedDeviceArray.length);
            Framework.getLogChannel("Ext.Benchmark").log(100000, "[BluetoothDefaultListener#updateTrustedDevices] called, array length: %1", (long)trustedDeviceArray.length);
            SettingsModelBank settingsModelBank = ModelAccess.getModels();
            BufferedListModel bufferedListModel = (BufferedListModel)settingsModelBank.btDeviceList;
            TrustedDevice trustedDevice = null;
            int n2 = -1;
            int n3 = -1;
            String string = null;
            boolean bl = true;
            try {
                bufferedListModel.beginTransaction();
                bufferedListModel.clear();
                for (int i = 0; i < trustedDeviceArray.length; ++i) {
                    Framework.getLogChannel("Ext.Benchmark").log(1000000, "[Startup] BluetoothDefaultListener#updateTrustedDevices: Trusted device: %1", (Object)trustedDeviceArray[i]);
                    this.logger.log(10000000, 721300, (Object)trustedDeviceArray[i].getDeviceAddress(), (Object)trustedDeviceArray[i].getDeviceName(), (Object)trustedDeviceArray[i]);
                    trustedDevice = trustedDeviceArray[i];
                    n2 = 0;
                    if (!trustedDeviceArray[i].getDeviceClass().equals("00600208")) {
                        this.logger.log(10000000, 721301);
                        bl = false;
                    }
                    if ((string = trustedDevice.getDeviceName()) == null || string.equals("")) {
                        string = trustedDevice.getDeviceAddress();
                    }
                    if (trustedDevice.getDeviceConnection() == 3) {
                        n3 = 0;
                        this.logger.log(10000000, 721302, (Object)string);
                    } else {
                        this.logger.log(10000000, 721303, (Object)string);
                        n3 = 1;
                    }
                    TrustedDeviceRow trustedDeviceRow = new TrustedDeviceRow(n2, string, n3, 1, trustedDevice.getDeviceAddress());
                    this.checkEnableConnectedIconInTrustedList(trustedDeviceRow);
                    this.logger.log(10000000, 721304, (Object)trustedDeviceRow);
                    bufferedListModel.addRow(trustedDeviceRow.getCells());
                }
                bufferedListModel.endTransaction();
                this.btApp.getItemManager().checkGreyOutDeleteAllDevicesAfterTrustedDevicesUpdate(bl);
            }
            catch (Exception exception) {
                this.logger.log(10000, 721305, (Throwable)exception);
            }
        } else {
            this.logger.log(100000, 721306, (long)n);
        }
    }

    public void updatePasskeyState(PasskeyStateStruct passkeyStateStruct, int n) {
        if (n == 1) {
            this.logger.log(10000000, 721307, (Object)passkeyStateStruct.btDeviceName);
            this.btApp.getPasskeyHelper().updatePasskeyState(passkeyStateStruct);
        } else {
            this.logger.log(100000, 721308, (long)n);
        }
    }

    public void updateServiceRequestState(ServiceRequestStateStruct serviceRequestStateStruct, int n) {
        if (n == 1) {
            this.logger.log(10000000, 721309);
        } else {
            this.logger.log(100000, 721310, (long)n);
        }
    }

    public void responseConnectService(String string, String string2, int n, int n2) {
        this.logger.log(10000000, 721311, (Object)string, (Object)string2, (long)n2);
    }

    public void responseAbortConnectService(int n) {
        this.logger.log(10000000, 721312, (long)n);
    }

    public void responseGetServices(String string, String string2, int[] nArray, int n) {
        this.logger.log(10000000, 721313, (long)n, (long)nArray.length);
    }

    public void responseAbortGetServices(int n) {
        this.logger.log(10000000, 721322, (long)n);
    }

    public void responseInquiry(int n, int n2) {
        this.logger.log(10000000, 721323, (long)n, (long)n2);
        this.btApp.getInquiryManager().responseInquiry(n, n2);
    }

    public void responseAbortInquiry(int n) {
        this.logger.log(10000000, 721324, (long)n);
    }

    public void responsePasskeyResponse(String string, String string2, int n) {
        this.logger.log(10000000, 721325, (Object)string, (Object)string2, (long)n);
    }

    public void responseRemoveAuthentication(String string, String string2, int n) {
        this.logger.log(10000000, 721326, (long)n);
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        boolean bl = this.btApp.getItemManager().checkGreyOutDeleteAllDevicesAfterDeletingDevice();
        switch (n) {
            case 0: {
                this.logger.log(10000000, 721327);
                settingsModelBank.btDeleteStateChoice.setValue(1);
                settingsModelBank.btDeleteStateChoice.setStatus(1);
                settingsModelBank.btDeleteAllStateChoice.setValue(0);
                settingsModelBank.btDeleteAllStateChoice.setStatus(1);
                if (bl) {
                    settingsModelBank.btHasMoreDevicesChoice.setValue(0);
                    this.logger.log(10000000, 721328);
                    break;
                }
                settingsModelBank.btHasMoreDevicesChoice.setValue(1);
                this.logger.log(10000000, 721329);
                break;
            }
            default: {
                this.logger.log(10000000, 721330);
                settingsModelBank.btDeleteStateChoice.setValue(-1);
                settingsModelBank.btDeleteStateChoice.setStatus(2);
                settingsModelBank.btDeleteAllStateChoice.setValue(-1);
                settingsModelBank.btDeleteAllStateChoice.setStatus(2);
            }
        }
    }

    public void responseServiceResponse(String string, String string2, int n, int n2) {
        this.logger.log(10000000, 721331, (long)n2);
    }

    public void responseAbortServiceResponse(int n) {
        this.logger.log(10000000, 721332, (long)n);
    }

    public void responseSwitchBTState(int n) {
        this.logger.log(10000000, 721333, (long)n);
    }

    public void responseReconnectAbort(int n) {
        this.logger.log(10000000, 721334, (long)n);
    }

    public void responseReconnectContinue(int n) {
        this.logger.log(10000000, 721335, (long)n);
    }

    public void responseAcceptIncomingServiceRequest(int n) {
        this.logger.log(10000000, 721336, (long)n);
    }

    public void updateIncomingServiceRequest(RequestIncomingService requestIncomingService, int n) {
        this.logger.log(10000000, 721337);
        if (n == 1) {
            this.logger.log(10000000, 721338, (Object)requestIncomingService);
            int n2 = this.btApp.getItemManager().getAllowedProfilesInHmi();
            int n3 = requestIncomingService.getBtServiceType();
            if (n3 == 0) {
                this.logger.log(10000000, 721339);
                return;
            }
            if ((n2 & n3) == n3) {
                this.logger.log(10000000, 721340, (Object)Integer.toBinaryString(n3), (Object)Integer.toBinaryString(n2));
                this.btApp.acceptIncomingRequest(requestIncomingService.btDeviceAddress, requestIncomingService.btServiceType, true);
            } else {
                this.logger.log(10000000, 721341, (Object)Integer.toBinaryString(n3), (Object)Integer.toBinaryString(n2));
                this.btApp.acceptIncomingRequest(requestIncomingService.btDeviceAddress, requestIncomingService.btServiceType, false);
            }
        } else {
            this.logger.log(10000000, 721342);
        }
    }

    public void responseSetCurrentSDPRecord(int n) {
        this.logger.log(10000000, 721343, (long)n);
    }

    public void updateCurrentSDPRecord(long l, int n) {
        this.logger.log(10000000, 721344);
        if (n == 1) {
            this.logger.log(10000000, 721345, l);
        } else {
            this.logger.log(10000000, 721346);
        }
    }

    public void updateSupportedBTProfiles(long l, int n) {
        this.logger.log(10000000, 721347);
        if (n == 1) {
            if (l == 0L) {
                this.logger.log(10000000, 721348);
                return;
            }
            this.logger.log(10000000, "[BluetoothDefaultListener#updateSupportedBTProfiles] Called, supported BT profiles: %2, bit field: %1", (Object)Long.toBinaryString(l), l);
            this.btApp.getItemManager().updateSupportedBTProfiles(l);
        } else {
            this.logger.log(10000000, 721350);
        }
    }

    public void updateMasterRoleRequestError(MasterRoleRequestStruct masterRoleRequestStruct, int n) {
        this.logger.log(10000000, 721351);
        if (n == 1) {
            this.logger.log(10000000, 721352, (Object)masterRoleRequestStruct);
            if (masterRoleRequestStruct.isRequested()) {
                this.btApp.getHmiApp().showPopup(110004);
            }
        } else {
            this.logger.log(10000000, 721353);
        }
    }

    public void updateReconnectIndicator(long l, int n) {
        if (n == 1) {
            this.logger.log(10000000, 721354, (Object)Long.toBinaryString(l), l);
            if (SysConst.getSysConst(43) == 0) {
                this.logger.log(10000000, 721355);
                return;
            }
            if (this.phoneService == null) {
                this.logger.log(10000, 721356);
                return;
            }
            this.btApp.getReconnectState().setReconnectState(l);
            if ((l & Long.MIN_VALUE) == Long.MIN_VALUE) {
                this.logger.log(10000000, 721357);
            }
            if (this.isTelephoneProfileReconnected(l)) {
                this.logger.log(10000000, 721358);
                this.phoneService.updateReconnectState(true);
                Framework.getLogChannel("Ext.Benchmark").log(100000, 721359);
            } else {
                this.logger.log(10000000, 721360);
                this.phoneService.updateReconnectState(false);
                Framework.getLogChannel("Ext.Benchmark").log(100000, 721361);
            }
        } else {
            this.logger.log(100000, 721362, (long)n);
        }
    }

    private boolean isTelephoneProfileReconnected(long l) {
        this.logger.log(100000, 721363);
        int[] nArray = new int[]{2, 4};
        boolean bl = false;
        for (int i = 0; i < nArray.length; ++i) {
            if ((l & (long)nArray[i]) == (long)nArray[i]) {
                this.logger.log(100000, 721364, (long)nArray[i]);
                bl = true;
            }
        }
        return bl;
    }

    public void responseRestoreFactorySettings(int n) {
        this.logger.log(10000000, 721365, (long)n);
        this.btApp.accessibleModeSelectedInHMI(BluetoothStorage.getDefaultDiscoverability(this.logger));
    }

    public void setPhoneService(PhoneService phoneService) {
        if (phoneService != null) {
            this.phoneService = phoneService;
        }
        this.logger.log(10000000, 721366);
    }

    public void unsetPhoneService() {
        this.phoneService = null;
        this.logger.log(10000000, 721367);
    }
}

