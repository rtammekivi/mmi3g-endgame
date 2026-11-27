/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.settings.app.bluetooth;

import de.audi.atip.diag.sw.SwDiagCommand;
import de.audi.atip.diag.sw.SwDiagnosisGateway;
import de.audi.tghu.settings.app.ModelAccess;
import de.audi.tghu.settings.app.SettingsModelBank;
import de.audi.tghu.settings.app.bluetooth.BluetoothApplication;
import de.audi.tghu.settings.app.bluetooth.BluetoothHMIApplication;
import de.audi.tghu.settings.app.bluetooth.BluetoothListener;
import de.audi.tghu.settings.app.bluetooth.BluetoothServiceImpl;
import de.audi.tghu.settings.app.bluetooth.simulation.BluetoothSimulation;
import org.dsi.ifc.bluetooth.DSIBluetooth;
import org.dsi.ifc.bluetooth.DSIBluetoothListener;
import org.dsi.ifc.bluetooth.DiscoveredDevice;
import org.dsi.ifc.bluetooth.MasterRoleRequestStruct;
import org.dsi.ifc.bluetooth.PasskeyStateStruct;
import org.dsi.ifc.bluetooth.TranslateElement;
import org.dsi.ifc.bluetooth.TrustedDevice;

public class BluetoothDiag
implements SwDiagnosisGateway {
    private static final String MODEL_BANK = "ModelBank";
    private static final String STATUS_LINE_MANAGER_STACK = "status_line_manager_stack";
    private static final String REPLACE_BLUETOOTH_CONTROLLER = "replace_bt_controller";
    private static final String UPDATE_PASSKEY_STATE_DISPLAY_16 = "update_passkeystate_display";
    private static final String UPDATE_PASSKEY_STATE_WAITING = "update_passkeystate_waiting";
    private static final String UPDATE_PASSKEY_STATE_NO_PASSKEY_REQUIRED = "update_passkeystate_no_passkey_required";
    private static final String UPDATE_PASSKEY_STATE_WAITING_16 = "update_passkeystate_waiting_16";
    private static final String UPDATE_DISCOVERED_DEVICE_1 = "update_discovered_device1";
    private static final String UPDATE_DISCOVERED_DEVICE_2 = "update_discovered_device2";
    private static final String UPDATE_DISCOVERED_DEVICE_3 = "update_discovered_device3";
    private static final String UPDATE_DISCOVERED_DEVICE_4_NO_PROFILES = "update_discovered_device4_no_profiles";
    private static final String RESPONSE_INQUIRY_FOUND = "response_inquiry_found";
    private static final String RESPONSE_INQUIRY_NOT_FOUND = "response_inquiry_not_found";
    private static final String RESPONSE_PASSKEY_RESPONSE = "response_passkey_response";
    private static final String RESPONSE_PASSKEY_RESPONSE_EXT = "response_passkey_response_ext";
    private static final String RESPONSE_PASSKEY_RESPONSE_EXT_ERROR = "response_passkey_response_ext_error";
    private static final String RESPONSE_GET_SERVICES = "response_get_services";
    private static final String RESPONSE_GET_SERVICES_NO_PROFILES = "response_get_services_no_profiles";
    private static final String UPDATE_TRANSLATE = "update_translate";
    private static final String UPDATE_TRANSLATE_ME = "update_translate_me";
    private static final String UPDATE_AUDIO_SOURCE_CONNECTED = "update_audio_source_connected";
    private static final String UPDATE_AUDIO_SOURCE_NOT_CONNECTED = "update_audio_source_not_connected";
    private static final String UPDATE_AVRCP_TARGET_CONNECTED = "update_avrcp_target_connected";
    private static final String UPDATE_AVRCP_TARGET_NOT_CONNECTED = "update_avrcp_target_not_connected";
    private static final String UPDATE_TRANSLATE_HANDSET = "update_translate_handset";
    private static final String RESPONSE_CONNECT_SERVICE = "response_connect_service";
    private static final String RESPONSE_CONNECT_SERVICE_ERROR = "response_connect_service_error";
    private static final String RESPONSE_REMOVE_AUTHENTICATION = "response_remove_authentication";
    private static final String RESPONSE_REMOVE_AUTHENTICATION_ERROR = "response_remove_authentication_error";
    private static final String UPDATE_BT_DISCOVERABILITY_ON = "update_bt_discoverability_on";
    private static final String UPDATE_BT_DISCOVERABILITY_OFF = "update_bt_discoverability_off";
    private static final String UPDATE_TRUSTED_DEVICES = "update_trusted_devices";
    private static final String UPDATE_TRUSTED_DEVICES_WITH_NO_NAME_AND_NO_PROFILES = "update_trusted_devices_no_name_no_profiles";
    private static final String UPDATE_USER_FRIENDLY_NAME = "update_user_friendly_name";
    private static final String UPDATE_TEL_MODE = "update_tel_mode";
    private static final String UPDATE_TEL_MODE_SIMAP_ENABLED = "update_tel_mode_simap_enabled";
    private static final String UPDATE_TEL_MODE_SIMAP_DISABLED = "update_tel_mode_simap_disabled";
    private static final String UPDATE_TRANSLATE_BTHS_CONNECTED = "update_translate_bths_connected";
    private static final String UPDATE_TRANSLATE_BTHS_DISCONNECTED = "update_translate_bths_disconnected";
    private static final String UPDATE_TRANSLATE_SIMAP_CONNECTED = "update_translate_simap_connected";
    private static final String UPDATE_TRANSLATE_SIMAP_DISCONNECTED = "update_translate_simap_disconnected";
    private static final String UPDATE_TRANSLATE_HFP_CONNECTED = "update_translate_hfp_connected";
    private static final String UPDATE_TRANSLATE_HFP_DISCONNECTED = "update_translate_hfp_disconnected";
    private static final String UPDATE_BLUETOOTH_ON = "update_bluetooth_on";
    private static final String UPDATE_BLUETOOTH_OFF = "update_bluetooth_off";
    private static final String UPDATE_BLUETOOTH_OFF_DIAGNOSIS = "update_bluetooth_off_diagnosis";
    private static final String UPDATE_ACCESSIBLE_ON = "update_accessible_on";
    private static final String UPDATE_ACCESSIBLE_OFF = "update_accessible_off";
    private static final String SAVE_IS_AUTO_DISCOVERABILITY_ON = "save_is_auto_discoverability_on";
    private static final String READ_IS_AUTO_DISCOVERABILITY_ON = "read_is_auto_discoverability_on";
    private static final String DISABLE_PROFILES_FOR_HMI = "disable_profiles_for_hmi";
    private static final String ENABLE_PROFILES_FOR_HMI = "enable_profiles_for_hmi";
    private static final String GET_ALLOWED_PROFILES_IN_HMI = "get_allowed_profiles_in_hmi";
    private static final String GET_ALLOWED_PROFILES_FOR_SDP = "get_allowed_profiles_for_sdp";
    private static final String TEL_ON_IN_HMI = "tel_on_in_hmi";
    private static final String NAD_AVAILABLE = "nad_available";
    private static final String RESPONSE_ABORT_INQUIRY = "response_abort_inquiry";
    private static final String RESPONSE_SWITCH_BT_STATE = "response_switch_bt_state";
    private static final String UPDATE_MASTER_ROLE_CHANGE_REQUESTED = "update_master_role_change_requested";
    private static final String UPDATE_MASTER_ROLE_CHANGE_NOT_REQUESTED = "update_master_role_change_not_requested";
    private static final String CLAMP_S_STATE = "sclampstate";
    private static final String SWITCH_ON = "switch_on";
    private static final String SWITCH_OFF = "switch_off";
    private static final String ACTIVE_LOCAL_BONDING = "active_local_bonding";
    private static final String ACTIVE_SIMAP_BONDING = "active_simap_bonding";
    private static final String ACTIVE_SERVICE_REQUEST = "active_service_request";
    private static final String CONNECTED_BTHS_DEVICES = "connected_bths_devices";
    private static final String DEVICE_ADDRESS_PROFILE_MAP = "device_address_profile_map";
    private static final String CMD_LIST_MANAGER = "cmd_list_manager";
    private static final String SET_CURSOR_POS_BT_MAIN = "set_cursor_pos_bt_main";
    private static final String SET_CURSOR_POS_BT_SEARCH = "set_cursor_pos_bt_search";
    private static final String DRIVE_FAST = "drive_fast";
    private static final String DRIVE_SLOW = "drive_slow";
    private static final String UPDATE_RECONNECT_INDICATOR_NO_REC = "update_reconnect_indicator_no_rec";
    private static final String UPDATE_RECONNECT_INDICATOR_REC = "update_reconnect_indicator_rec";
    private static final String UPDATE_RECONNECT_INDICATOR_REC_IN_FUTURE = "update_reconnect_indicator_rec_in_future";
    private static final String SET_SIM_INSERTED = "set_SIM_inserted";
    private static final String SET_SIM_NOT_INSERTED = "set_SIM_not_inserted";
    private String[] keys = new String[]{"ModelBank", "active_local_bonding", "active_simap_bonding", "active_service_request", "status_line_manager_stack", "connected_bths_devices", "device_address_profile_map", "read_is_auto_discoverability_on", "get_allowed_profiles_in_hmi", "get_allowed_profiles_for_sdp", "cmd_list_manager"};
    private String[] commandsStrings = new String[]{"replace_bt_controller", "update_passkeystate_display", "update_passkeystate_waiting", "update_passkeystate_waiting_16", "update_passkeystate_no_passkey_required", "update_discovered_device1", "update_discovered_device2", "update_discovered_device3", "update_discovered_device4_no_profiles", "response_abort_inquiry", "response_inquiry_found", "response_inquiry_not_found", "response_passkey_response", "response_passkey_response_ext", "response_passkey_response_ext_error", "response_connect_service", "response_connect_service_error", "response_get_services", "response_get_services_no_profiles", "update_translate", "response_remove_authentication", "response_remove_authentication_error", "update_trusted_devices", "update_bt_discoverability_off", "update_bt_discoverability_on", "sclampstate", "update_tel_mode", "update_tel_mode_simap_enabled", "update_tel_mode_simap_disabled", "update_user_friendly_name", "update_trusted_devices_no_name_no_profiles", "switch_on", "switch_off", "update_translate_bths_connected", "update_translate_bths_disconnected", "update_translate_simap_connected", "update_translate_simap_disconnected", "update_translate_hfp_connected", "update_translate_hfp_disconnected", "update_audio_source_connected", "update_audio_source_not_connected", "update_avrcp_target_connected", "update_avrcp_target_not_connected", "update_bluetooth_on", "update_bluetooth_off", "update_bluetooth_off_diagnosis", "update_accessible_on", "update_accessible_off", "update_translate_me", "update_translate_handset", "save_is_auto_discoverability_on", "disable_profiles_for_hmi", "enable_profiles_for_hmi", "tel_on_in_hmi", "nad_available", "response_switch_bt_state", "set_cursor_pos_bt_main", "set_cursor_pos_bt_search", "drive_fast", "drive_slow", "update_reconnect_indicator_no_rec", "update_reconnect_indicator_rec", "update_reconnect_indicator_rec_in_future", "set_SIM_inserted", "set_SIM_not_inserted", "update_master_role_change_requested", "update_master_role_change_not_requested"};
    private SwDiagCommand[] commands;
    private BluetoothApplication btApp;
    private BluetoothListener btListener;
    private BluetoothHMIApplication hmiApp;

    public BluetoothDiag(BluetoothApplication bluetoothApplication, BluetoothListener bluetoothListener, BluetoothHMIApplication bluetoothHMIApplication) {
        this.btApp = bluetoothApplication;
        this.hmiApp = bluetoothHMIApplication;
        this.btListener = bluetoothListener;
        this.commands = new SwDiagCommand[this.commandsStrings.length];
        for (int i = 0; i < this.commandsStrings.length; ++i) {
            this.commands[i] = new SwDiagCommand((String)this.commandsStrings[i], (String)"");
        }
    }

    public int getId() {
        return this.hmiApp.getId();
    }

    public String[] getKeys() {
        return this.keys;
    }

    public String getName() {
        return "Bluetooth";
    }

    public Object getValue(String string) {
        if (string.equals((Object)MODEL_BANK)) {
            return ModelAccess.getModels();
        }
        if (string.equals((Object)ACTIVE_LOCAL_BONDING)) {
            return "" + this.btApp.isActiveLocalBondingProcess();
        }
        if (string.equals((Object)ACTIVE_SERVICE_REQUEST)) {
            return "" + this.btApp.isActiveProfileRequest();
        }
        if (string.equals((Object)ACTIVE_SIMAP_BONDING)) {
            return "" + this.btApp.isSimapBonding();
        }
        if (string.equals((Object)STATUS_LINE_MANAGER_STACK)) {
            return this.btApp.getStatusLineManager().toString();
        }
        if (string.equals((Object)READ_IS_AUTO_DISCOVERABILITY_ON)) {
            return "" + this.btApp.getStorage().getDiscoverabilityActive();
        }
        if (string.equals((Object)GET_ALLOWED_PROFILES_FOR_SDP)) {
            System.out.println((String)("allowed profiles: " + this.btApp.getItemManager().getAllowedProfilesForSdp()));
            return this.btApp.getItemManager().getAllowedProfilesForSdpAsBinaryString();
        }
        if (string.equals((Object)GET_ALLOWED_PROFILES_IN_HMI)) {
            System.out.println((String)("allowed profiles: " + this.btApp.getItemManager().getAllowedProfilesInHmi()));
            return this.btApp.getItemManager().getAllowedProfilesInHmiAsBinaryString();
        }
        if (string.equals((Object)CMD_LIST_MANAGER)) {
            return this.btApp.getCmdListManager().toString();
        }
        if (string.equals((Object)CONNECTED_BTHS_DEVICES)) {
            String[] stringArray = this.btApp.getBthsDevices();
            StringBuffer stringBuffer = new StringBuffer((int)20);
            for (int i = 0; i < stringArray.length; ++i) {
                stringBuffer.append((String)stringArray[i]);
                stringBuffer.append((String)"\n");
            }
            return stringBuffer.toString();
        }
        if (string.equals((Object)DEVICE_ADDRESS_PROFILE_MAP)) {
            return this.btApp.getDeviceAddressProfileMap().toString();
        }
        System.err.println((String)("Unhandled key '" + string + "'!"));
        return null;
    }

    public String[] getCommands() {
        return this.commandsStrings;
    }

    public int processCommand(String string, Object object) {
            try {
                if (string.equals((Object)REPLACE_BLUETOOTH_CONTROLLER)) {
                    this.btApp.setBluetooth((DSIBluetooth)new BluetoothSimulation((DSIBluetoothListener)this.btListener));
                } else if (string.equals((Object)UPDATE_PASSKEY_STATE_DISPLAY_16)) {
                    this.btListener.updatePasskeyState((PasskeyStateStruct)new PasskeyStateStruct((int)2, (String)"0x01", (String)"Hubertus", (String)"01234567890123456"), (int)1);
                } else if (string.equals((Object)UPDATE_PASSKEY_STATE_WAITING)) {
                    this.btListener.updatePasskeyState((PasskeyStateStruct)new PasskeyStateStruct((int)1, (String)"0x01", (String)"Hubertus", (String)"4711"), (int)1);
                } else if (string.equals((Object)UPDATE_PASSKEY_STATE_WAITING_16)) {
                    this.btListener.updatePasskeyState((PasskeyStateStruct)new PasskeyStateStruct((int)1, (String)"0x01", (String)"Hubertus", (String)"1234567890123456"), (int)1);
                } else if (string.equals((Object)UPDATE_PASSKEY_STATE_NO_PASSKEY_REQUIRED)) {
                    this.btListener.updatePasskeyState((PasskeyStateStruct)new PasskeyStateStruct((int)0, (String)"0x01", (String)"Hubertus", (String)"1234567890123456"), (int)1);
                } else if (string.equals((Object)UPDATE_DISCOVERED_DEVICE_1)) {
                    this.btListener.updateDiscoveredDevices((DiscoveredDevice)new DiscoveredDevice((String)"Audio Player", (String)"0x01", (String)"X", new int[]{262144, 1024, 4}), (int)1);
                } else if (string.equals((Object)UPDATE_DISCOVERED_DEVICE_2)) {
                    this.btListener.updateDiscoveredDevices((DiscoveredDevice)new DiscoveredDevice((String)"Bar", (String)"0x02", (String)"X", new int[]{4, 8, 2, 16, 0x100000}), (int)1);
                } else if (string.equals((Object)UPDATE_DISCOVERED_DEVICE_3)) {
                    this.btListener.updateDiscoveredDevices((DiscoveredDevice)new DiscoveredDevice((String)"", (String)"0x03", (String)"X", new int[]{2}), (int)1);
                } else if (string.equals((Object)UPDATE_DISCOVERED_DEVICE_4_NO_PROFILES)) {
                    this.btListener.updateDiscoveredDevices((DiscoveredDevice)new DiscoveredDevice((String)"Device_no_profiles", (String)"0x04", (String)"X", new int[0]), (int)1);
                } else if (string.equals((Object)RESPONSE_GET_SERVICES)) {
                    this.btListener.responseGetServices((String)"0x04", (String)"Device_no_profiles", new int[]{1, 3, 4}, (int)0);
                } else if (string.equals((Object)RESPONSE_GET_SERVICES_NO_PROFILES)) {
                    this.btListener.responseGetServices((String)"0x04", (String)"Device_no_profiles", new int[0], (int)0);
                } else if (string.equals((Object)RESPONSE_INQUIRY_FOUND)) {
                    this.btListener.responseInquiry((int)1, (int)0);
                } else if (string.equals((Object)RESPONSE_INQUIRY_NOT_FOUND)) {
                    this.btListener.responseInquiry((int)0, (int)0);
                } else if (string.equals((Object)RESPONSE_PASSKEY_RESPONSE)) {
                    this.btListener.responsePasskeyResponse((String)"0x01", (String)"Foobar", (int)0);
                } else if (string.equals((Object)RESPONSE_PASSKEY_RESPONSE_EXT)) {
                    this.btListener.responsePasskeyResponse((String)"0x01", (String)"Foobar", (int)0);
                } else if (string.equals((Object)RESPONSE_PASSKEY_RESPONSE_EXT_ERROR)) {
                    this.btListener.responsePasskeyResponse((String)"0x03", (String)"Foobar", (int)5);
                } else if (string.equals((Object)UPDATE_TRANSLATE)) {
                    TranslateElement translateElement = new TranslateElement((String)"0x01", (int)2, (int)1, (String)"x", (String)"y");
                    TranslateElement translateElement2 = new TranslateElement((String)"0x01", (int)4, (int)2, (String)"x", (String)"y");
                    TranslateElement translateElement3 = new TranslateElement((String)"0x01", (int)1024, (int)2, (String)"x", (String)"y");
                    TranslateElement translateElement4 = new TranslateElement((String)"0x01", (int)262144, (int)1, (String)"x", (String)"y");
                    TranslateElement translateElement5 = new TranslateElement((String)"0x01", (int)64, (int)1, (String)"x", (String)"y");
                    TranslateElement translateElement6 = new TranslateElement((String)"0x02", (int)4, (int)1, (String)"x", (String)"y");
                    TranslateElement translateElement7 = new TranslateElement((String)"0x02", (int)256, (int)1, (String)"x", (String)"y");
                    TranslateElement translateElement8 = new TranslateElement((String)"0x03", (int)16, (int)1, (String)"x", (String)"y");
                    TranslateElement translateElement9 = new TranslateElement((String)"0x03", (int)2048, (int)1, (String)"x", (String)"y");
                    TranslateElement translateElement10 = new TranslateElement((String)"0x04", (int)8192, (int)1, (String)"x", (String)"y");
                    TranslateElement translateElement11 = new TranslateElement((String)"0x04", (int)512, (int)1, (String)"x", (String)"y");
                    this.btListener.updateTranslate(new TranslateElement[]{translateElement, translateElement2, translateElement3, translateElement4, translateElement5, translateElement6, translateElement7, translateElement8, translateElement9, translateElement10, translateElement11}, (int)1);
                } else if (string.equals((Object)UPDATE_TRANSLATE_HANDSET)) {
                    TranslateElement translateElement = new TranslateElement((String)"0x03", (int)16, (int)1, (String)"x", (String)"y");
                    this.btListener.updateTranslate(new TranslateElement[]{translateElement}, (int)1);
                } else if (string.equals((Object)UPDATE_TRANSLATE_ME)) {
                    TranslateElement translateElement = new TranslateElement((String)"0x01", (int)2, (int)1, (String)"x", (String)"y");
                    TranslateElement translateElement12 = new TranslateElement((String)"0x01", (int)4, (int)1, (String)"x", (String)"y");
                    this.btListener.updateTranslate(new TranslateElement[]{translateElement, translateElement12}, (int)1);
                } else if (string.equals((Object)UPDATE_TRANSLATE_HFP_CONNECTED)) {
                    TranslateElement translateElement = new TranslateElement((String)"0x01", (int)2, (int)2, (String)"x", (String)"y");
                    this.btListener.updateTranslate(new TranslateElement[]{translateElement}, (int)1);
                } else if (string.equals((Object)UPDATE_TRANSLATE_HFP_DISCONNECTED)) {
                    TranslateElement translateElement = new TranslateElement((String)"0x01", (int)2, (int)1, (String)"x", (String)"y");
                    this.btListener.updateTranslate(new TranslateElement[]{translateElement}, (int)1);
                } else if (string.equals((Object)UPDATE_TRANSLATE_SIMAP_DISCONNECTED)) {
                    TranslateElement translateElement = new TranslateElement((String)"0x01", (int)4, (int)1, (String)"x", (String)"y");
                    this.btListener.updateTranslate(new TranslateElement[]{translateElement}, (int)1);
                } else if (string.equals((Object)UPDATE_TRANSLATE_SIMAP_CONNECTED)) {
                    TranslateElement translateElement = new TranslateElement((String)"0x01", (int)4, (int)2, (String)"x", (String)"y");
                    this.btListener.updateTranslate(new TranslateElement[]{translateElement}, (int)1);
                } else if (string.equals((Object)UPDATE_TRANSLATE_BTHS_CONNECTED)) {
                    TranslateElement translateElement = new TranslateElement((String)"0x01", (int)16, (int)2, (String)"x", (String)"y");
                    this.btListener.updateTranslate(new TranslateElement[]{translateElement}, (int)1);
                } else if (string.equals((Object)UPDATE_TRANSLATE_BTHS_DISCONNECTED)) {
                    TranslateElement translateElement = new TranslateElement((String)"0x01", (int)16, (int)1, (String)"x", (String)"y");
                    this.btListener.updateTranslate(new TranslateElement[]{translateElement}, (int)1);
                } else if (string.equals((Object)UPDATE_AUDIO_SOURCE_CONNECTED)) {
                    TranslateElement translateElement = new TranslateElement((String)"0x01", (int)1024, (int)2, (String)"x", (String)"y");
                    this.btListener.updateTranslate(new TranslateElement[]{translateElement}, (int)1);
                } else if (string.equals((Object)UPDATE_AUDIO_SOURCE_NOT_CONNECTED)) {
                    TranslateElement translateElement = new TranslateElement((String)"0x01", (int)1024, (int)1, (String)"x", (String)"y");
                    this.btListener.updateTranslate(new TranslateElement[]{translateElement}, (int)1);
                } else if (string.equals((Object)UPDATE_AVRCP_TARGET_CONNECTED)) {
                    TranslateElement translateElement = new TranslateElement((String)"0x01", (int)262144, (int)2, (String)"x", (String)"y");
                    this.btListener.updateTranslate(new TranslateElement[]{translateElement}, (int)1);
                } else if (string.equals((Object)UPDATE_AVRCP_TARGET_NOT_CONNECTED)) {
                    TranslateElement translateElement = new TranslateElement((String)"0x01", (int)262144, (int)1, (String)"x", (String)"y");
                    this.btListener.updateTranslate(new TranslateElement[]{translateElement}, (int)1);
                } else if (string.equals((Object)UPDATE_BLUETOOTH_OFF)) {
                    this.btListener.updateBTState((int)1, (int)1);
                } else if (string.equals((Object)UPDATE_BLUETOOTH_OFF_DIAGNOSIS)) {
                    this.btListener.updateBTState((int)5, (int)1);
                } else if (string.equals((Object)UPDATE_BLUETOOTH_ON)) {
                    this.btListener.updateBTState((int)0, (int)1);
                } else if (string.equals((Object)UPDATE_ACCESSIBLE_OFF)) {
                    this.btListener.updateAccessibleMode((int)3, (int)1);
                } else if (string.equals((Object)UPDATE_ACCESSIBLE_ON)) {
                    this.btListener.updateAccessibleMode((int)4, (int)1);
                } else if (string.equals((Object)RESPONSE_CONNECT_SERVICE)) {
                    this.btListener.responseConnectService((String)"0x01", (String)"Foo", (int)4, (int)0);
                } else if (string.equals((Object)RESPONSE_CONNECT_SERVICE_ERROR)) {
                    this.btListener.responseConnectService((String)"0x01", (String)"Foo", (int)4, (int)3);
                } else if (string.equals((Object)RESPONSE_REMOVE_AUTHENTICATION)) {
                    this.btListener.responseRemoveAuthentication((String)"0x01", (String)"Foo", (int)0);
                } else if (string.equals((Object)RESPONSE_REMOVE_AUTHENTICATION_ERROR)) {
                    this.btListener.responseRemoveAuthentication((String)"0x01", (String)"Foo", (int)2);
                } else if (string.equals((Object)UPDATE_TRUSTED_DEVICES)) {
                    boolean bl = Boolean.valueOf((String)((String)object)).booleanValue();
                    System.out.println((String)("Boolean: " + bl));
                    TrustedDevice[] trustedDeviceArray = null;
                    if (bl) {
                        trustedDeviceArray = new TrustedDevice[5];
                        trustedDeviceArray[0] = new TrustedDevice((String)"device_name_several_profiles", (String)"0x01", (String)"device_class", (int)0, (int)3, (int)0);
                        trustedDeviceArray[1] = new TrustedDevice((String)"device_name_one_profile", (String)"0x02", (String)"device_class", (int)0, (int)3, (int)0);
                        trustedDeviceArray[2] = new TrustedDevice((String)"device_name_bths", (String)"0x03", (String)"device_class", (int)0, (int)3, (int)0);
                        trustedDeviceArray[3] = new TrustedDevice((String)"device_name_no_profiles_1", (String)"0x04", (String)"device_class", (int)0, (int)3, (int)0);
                        trustedDeviceArray[4] = new TrustedDevice((String)"device_name_no_profiles_2", (String)"0x05", (String)"device_class", (int)0, (int)3, (int)0);
                    } else {
                        trustedDeviceArray = new TrustedDevice[5];
                        trustedDeviceArray[0] = new TrustedDevice((String)"device_name", (String)"0x01", (String)"device_class", (int)0, (int)1, (int)0);
                        trustedDeviceArray[1] = new TrustedDevice((String)"device_name_one_profile", (String)"0x02", (String)"device_class", (int)0, (int)1, (int)0);
                        trustedDeviceArray[2] = new TrustedDevice((String)"device_name_bths", (String)"0x03", (String)"device_class", (int)0, (int)1, (int)0);
                        trustedDeviceArray[3] = new TrustedDevice((String)"device_name_no_profiles_1", (String)"0x04", (String)"device_class", (int)0, (int)3, (int)0);
                        trustedDeviceArray[4] = new TrustedDevice((String)"device_name_no_profiles_2", (String)"0x05", (String)"device_class", (int)0, (int)3, (int)0);
                    }
                    this.btListener.updateTrustedDevices(trustedDeviceArray, (int)1);
                } else if (string.equals((Object)UPDATE_TRUSTED_DEVICES_WITH_NO_NAME_AND_NO_PROFILES)) {
                    TrustedDevice[] trustedDeviceArray = new TrustedDevice[1];
                    trustedDeviceArray[0] = new TrustedDevice((String)"", (String)"0x01", (String)"device_class", (int)0, (int)0, (int)0);
                    this.btListener.updateTrustedDevices(trustedDeviceArray, (int)1);
                } else if (string.equals((Object)UPDATE_BT_DISCOVERABILITY_OFF)) {
                    this.btListener.updateAccessibleMode((int)3, (int)1);
                } else if (string.equals((Object)UPDATE_BT_DISCOVERABILITY_ON)) {
                    this.btListener.updateAccessibleMode((int)4, (int)1);
                } else if (string.startsWith((String)CLAMP_S_STATE)) {
                    this.btApp.changeClampSState((int)Integer.parseInt((String)object.toString()));
                } else if (string.equals((Object)UPDATE_TEL_MODE)) {
                    this.btApp.getBluetoothService().updateTelMode((int)Integer.parseInt((String)object.toString()));
                } else if (string.equals((Object)UPDATE_TEL_MODE_SIMAP_ENABLED)) {
                    this.btApp.getBluetoothService().updateTelMode((int)0);
                } else if (string.equals((Object)UPDATE_TEL_MODE_SIMAP_DISABLED)) {
                    this.btApp.getBluetoothService().updateTelMode((int)4);
                } else if (string.equals((Object)UPDATE_USER_FRIENDLY_NAME)) {
                    this.btListener.updateUserFriendlyName((String)object.toString(), (int)1);
                } else if (string.equals((Object)SWITCH_ON)) {
                    this.btListener.updateBTState((int)0, (int)1);
                } else if (string.equals((Object)SWITCH_OFF)) {
                    this.btListener.updateBTState((int)1, (int)1);
                } else if (string.equals((Object)SAVE_IS_AUTO_DISCOVERABILITY_ON)) {
                    this.btApp.getStorage().saveDiscoverabilityMode((int)Integer.valueOf((String)((String)object)).intValue());
                } else if (string.equals((Object)DISABLE_PROFILES_FOR_HMI)) {
                    int n = Integer.valueOf((String)((String)object)).intValue();
                    this.btApp.getItemManager().disableProfilesForHmi(new int[]{n});
                } else if (string.equals((Object)ENABLE_PROFILES_FOR_HMI)) {
                    int n = Integer.valueOf((String)((String)object)).intValue();
                    this.btApp.getItemManager().enableProfilesForHmi(new int[]{n});
                } else if (string.equals((Object)TEL_ON_IN_HMI)) {
                    this.btApp.getBluetoothService().setTelSwitchedOn((boolean)Boolean.valueOf((String)(object)).booleanValue());
                } else if (string.equals((Object)NAD_AVAILABLE)) {
                    this.btApp.getBluetoothService().setNADAvailable((boolean)Boolean.valueOf((String)((String)object)).booleanValue());
                } else if (string.equals((Object)RESPONSE_ABORT_INQUIRY)) {
                    this.btListener.responseAbortInquiry((int)0);
                } else if (string.equals((Object)RESPONSE_SWITCH_BT_STATE)) {
                    this.btListener.responseSwitchBTState((int)0);
                } else if (string.equals((Object)SET_CURSOR_POS_BT_MAIN)) {
                    SettingsModelBank settingsModelBank = ModelAccess.getModels();
                    settingsModelBank.bluetoothMainCursorposChoice.setValue((int)Integer.valueOf((String)(object)).intValue());
                } else if (string.equals((Object)SET_CURSOR_POS_BT_SEARCH)) {
                    SettingsModelBank settingsModelBank = ModelAccess.getModels();
                    settingsModelBank.btBondingMainSetCursorPosChoice.setValue((int)Integer.valueOf((String)((String)object)).intValue());
                } else if (string.equals((Object)DRIVE_FAST)) {
                    this.btApp.getBtAccessibleHandler().exceedsUpperThreshold();
                } else if (string.equals((Object)DRIVE_SLOW)) {
                    this.btApp.getBtAccessibleHandler().belowLowerThreshold();
                } else if (string.equals((Object)UPDATE_RECONNECT_INDICATOR_REC)) {
                    this.btListener.updateReconnectIndicator((long)2L, (int)1);
                } else if (string.equals((Object)UPDATE_RECONNECT_INDICATOR_NO_REC)) {
                    this.btListener.updateReconnectIndicator((long)0L, (int)1);
                } else if (string.equals((Object)UPDATE_RECONNECT_INDICATOR_REC_IN_FUTURE)) {
                    this.btListener.updateReconnectIndicator((long)-9223372036854775806L, (int)1);
                } else if (string.equals((Object)SET_SIM_INSERTED)) {
                    ((BluetoothServiceImpl)this.btApp.getBluetoothService()).setSimInserted((boolean)true);
                } else if (string.equals((Object)SET_SIM_NOT_INSERTED)) {
                    ((BluetoothServiceImpl)this.btApp.getBluetoothService()).setSimInserted((boolean)false);
                } else if (string.equals((Object)UPDATE_MASTER_ROLE_CHANGE_REQUESTED)) {
                    this.btListener.updateMasterRoleRequestError((MasterRoleRequestStruct)new MasterRoleRequestStruct((String)"00:ff:45:ab:de", (String)"Any", (boolean)true), (int)1);
                } else if (string.equals((Object)UPDATE_MASTER_ROLE_CHANGE_NOT_REQUESTED)) {
                    this.btListener.updateMasterRoleRequestError((MasterRoleRequestStruct)new MasterRoleRequestStruct((String)"00:ff:45:ab:de", (String)"Any", (boolean)false), (int)1);
                } else {
                    return -10;
                }
            }
            catch (Exception exception) {
                exception.printStackTrace();
                return -1;
            }
        return 0;
    }
}

