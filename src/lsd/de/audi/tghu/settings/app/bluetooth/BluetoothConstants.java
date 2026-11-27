// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.settings.app.bluetooth;

import de.audi.atip.interapp.BluetoothService;
import org.dsi.ifc.bluetooth.DSIBluetoothListener;
import org.dsi.ifc.bluetooth.DSIBluetooth;
import de.audi.tghu.settings.app.bluetooth.BluetoothHelper;

public final class BluetoothConstants
{
    static final int MODULE_ID = 12;
    public static final String LOGCH_APP = "App.Bluetooth.Main";
    public static final String LOGCH_STORAGE = "App.Bluetooth.Storage";
    public static final String LOGCH_DSI = "App.Bluetooth.DSI";
    public static final String LOGCH_HMI = "App.Bluetooth.HMI";
    public static final String LOGCH_EXT_BENCH = "Ext.Benchmark";
    public static final String LOGCH_MODELS = "App.Bluetooth.Models";
    public static final String DSI_BLUETOOTH_NAME;
    public static final String BLUETOOTH_LISTENER_NAME;
    public static final String BT_SERVICE_NAME;
    public static final String PHONE_APP_NAME = "AppPhone";
    public static final int MEDIATOR_VALUE_UNAVAILABLE = -1;
    public static final int MEDIATOR_VALUE_AVAILABLE = 0;
    public static final int FILTERED_OUT_PROFILE = -1;
    public static final int[] SEARCH_ALL_DEVICES;
    public static final int[] SEARCH_ALL_DEVICES_NO_AUDIO;
    public static final int[] SEARCH_ALL_DEVICES_NO_NAD;
    public static final int[] SEARCH_ALL_DEVICES_NO_NAD_NO_AUDIO;
    public static final int[] SEARCH_ALL_DEVICES_NO_NAD_NO_PHONE_APP;
    public static final int[] SEARCH_ALL_DEVICES_NO_NAD_NO_PHONE_APP_NO_AUDIO;
    public static final int[] SEARCH_AUDIO_DEVICES;
    public static final int[] SEARCH_MOBILE_DEVICES;
    public static final int[] SEARCH_MOBILE_DEVICES_NO_NAD;
    public static final int[] SEARCH_AUDIO_ACCESSORY_DEVICES;
    public static final int[] SEARCH_MOBILE_ACCESSORY_DEVICES;
    public static final int[] SEARCH_MOBILE_ACCESSORY_DEVICES_NO_NAD;
    static final int BT_DISABLE_PHONE_ITEMS = 1;
    static final int BT_ENABLE_PHONE_ITEMS = 0;
    static final int BT_TRUSTED_LIST_DEVICE_TYPE_CELL = 0;
    static final int BT_TRUSTED_LIST_DEVICE_NAME_CELL = 1;
    static final int BT_TRUSTED_LIST_DEVICE_CONNECTED_CELL = 2;
    static final int BT_TRUSTED_LIST_ARROW_CELL = 3;
    static final int BT_TRUSTED_LIST_DEVICE_ADDRESS_CELL = 4;
    static final int BT_TRUSTED_LIST_CONNECTED_VALUE = 0;
    static final int BT_TRUSTED_LIST_NOT_CONNECTED_VALUE = 1;
    static final int BT_TRUSTED_LIST_NUMBER_OF_CELLS = 6;
    static final int BT_TRUSTED_LIST_GREY_OUT_CELL = 5;
    static final int BT_TRUSTED_LIST_GREY_OUT_VALUE = 0;
    static final int BT_TRUSTED_LIST_NOT_GREY_OUT_VALUE = 1;
    static final int BT_SEARCH_LIST_DEVICE_NAME_CELL = 0;
    static final int BT_SEARCH_LIST_ARROW_CELL = 1;
    public static final int BT_SEARCH_LIST_DEVICE_ADDRESS_CELL = 2;
    static final int BT_SEARCH_LIST_PROFILES_CELL = 3;
    static final int BT_SEARCH_LIST_GREY_OUT_CELL = 4;
    static final int BT_SEARCH_LIST_NUMBER_OF_CELLS = 5;
    static final int BT_SEARCH_LIST_CONNECTED_VALUE = 0;
    static final int BT_SEARCH_LIST_NOT_CONNECTED_VALUE = 1;
    static final int BT_SEARCH_LIST_GREY_OUT_VALUE = 0;
    static final int BT_SEARCH_LIST_NOT_GREY_OUT_VALUE = 1;
    static final int BT_SEARCH_PROFILE_LIST_ICON_CELL = 0;
    static final int BT_SEARCH_PROFILE_LIST_PROFILE_NAME_CELL = 1;
    static final int BT_SEARCH_PROFILE_LIST_CONNECTED_CELL = 2;
    static final int BT_SEARCH_PROFILE_LIST_PROFILE_TYPE_CELL = 3;
    static final int BT_SEARCH_PROFILE_LIST_GREY_OUT_CELL = 4;
    static final int BT_SEARCH_PROFILE_LIST_NUMBER_OF_CELLS = 5;
    static final int BT_SEARCH_PROFILE_LIST_GREY_OUT_VALUE = 0;
    static final int BT_SEARCH_PROFILE_LIST_NOT_GREY_OUT_VALUE = 1;
    static final int BT_TRUSTED_PROFILE_LIST_CONNECTED_VALUE = 0;
    static final int BT_TRUSTED_PROFILE_LIST_NOT_CONNECTED_VALUE = 1;
    static final int BT_TRUSTED_PROFILE_LIST_CONNECTED_CELL = 2;
    static final int BT_TRUSTED_PROFILE_LIST_NUMBER_OF_CELLS = 6;
    static final int BT_TRUSTED_PROFILE_LIST_GREY_OUT_CELL = 4;
    static final int BT_TRUSTED_PROFILE_LIST_GREY_OUT_VALUE = 0;
    static final int BT_TRUSTED_PROFILE_LIST_NOT_GREY_OUT_VALUE = 1;
    static final int BT_TRUSTED_PROFILE_LIST_PROFILE_NAME_VALUE_CELL = 3;
    static final int BT_TRUSTED_PROFILE_LIST_PROFILE_VALUE_CELL = 5;
    static final int BT_TRUSTED_PROFILE_LIST_CONNECT_TEXT_VALUE = 0;
    static final int BT_TRUSTED_PROFILE_LIST_DISCONNECT_TEXT_VALUE = 1;
    static final int BT_TRUSTED_PROFILE_LIST_CONNECT_DISCONNECT_TEXT_CELL = 1;
    static final int BT_TRUSTED_PROFILE_ARROW_DISPLAYED = 0;
    static final int BT_TRUSTED_PROFILE_ARROW_NOT_DISPLAYED = 1;
    static final int BT_INQUIRY_DURATION = 8;
    static final int BT_MAX_NUM = 20;
    static final int BT_DELETE_ALL_DEVICES_BUTTON_DISABLED = 1;
    static final int BT_DELETE_ALL_DEVICES_BUTTON_ENABLED = 0;
    static final int BT_USER_FRIENDLY_NAME_MAX_LENGTH = 20;
    public static final int BT_ALL_DEVICES = 0;
    public static final int BT_MOBILE_DEVICES = 1;
    public static final int BT_AUDIO_DEVICES = 2;
    public static final int BT_AUDIO_ACCESSORY_DEVICES = 3;
    public static final int BT_MOBILE_ACCESSORY_DEVICES = 4;
    public static final int BT_CURS_POS_SEARCH_MOBILE = 1;
    public static final int BT_CURS_POS_SEARCH_AUDIO = 2;
    public static final int BT_CURS_POS_SEARCH_MOBILE_ACCESSORY = 3;
    public static final int BT_CURS_POS_SEARCH_ALL = 0;
    public static final int BT_EXIT_TO_MEDIA = 0;
    public static final int BT_EXIT_TO_PHONE = 1;
    public static final int BT_EXIT_TO_BLUETOOTH = -1;
    public static final int BT_EXIT_TO_ADDRESSBOOK = 2;
    public static final int BT_DEVICES_ONLY_DELETE_VISIBLE = 3;
    public static final int BT_DEVICES_ALL_ENABLED = 0;
    public static final int BT_DEVICES_CONNECT_DISABLED = 1;
    public static final int BT_DEVICES_CONNECT_ENABLED = 0;
    public static final int BT_DEVICES_DISCONNECT_DISABLED = 1;
    public static final int BT_DEVICES_DISCONNECT_ENABLED = 0;
    public static final int CLAMP_S_ON = 1;
    public static final int CLAMP_S_OFF = 0;
    public static final int BT_ACCESSIBLE_OFF = 0;
    public static final int BT_ACCESSIBLE_ON = 1;
    public static final int BT_ACCESSIBLE_AUTO = 2;
    public static final int BT_SWITCH_TO_BONDING = 1;
    public static final int BT_SWITCH_TO_MAIN = 0;
    public static final int BT_SWITCH_TO_ADDRESS_BOOK_BONDING = 2;
    public static final int BT_SWITCH_TO_PHONE_BONDING = 4;
    public static final int BT_ENABLE_CANCEL_INQUIRY_BUTTON = 0;
    public static final int BT_DISABLE_CANCEL_INQUIRY_BUTTON = 1;
    public static final int BT_PIN_SPELLER_MAX_LENGTH = 16;
    public static final int BT_PIN_SPELLER_MIN_LENGTH = 4;
    public static final int BT_SIMAP_PIN_LENGTH = 16;
    public static final int COLOR_RED = 0;
    public static final int COLOR_GREEN = 1;
    public static final int BT_ALLOWED_PROFILES_IN_TRUSTED_LIST;
    public static final int BT_ALLOWED_PROFILES;
    public static final int BT_ALLOWED_PROFILES_EXTERNAL_CONNECTED_SCREEN;
    public static final String BT_DEVICE_CLASS_HANDSET = "00600208";
    public static final long INTENDED_RECONNECT_MASK = Long.MIN_VALUE;
    public static final int DO_SERVICE_UPGRADE = 1;
    public static final int DO_NOT_SERVICE_UPGRADE = 0;
    public static final int EXCEEDS_SPEED_THRESHOLD = 1;
    public static final int BELOW_SPEED_THRESHOLD = 0;
    
    private static int getAllowedProfilesInTrustedList() {
        int n = 0;
        if (BluetoothHelper.isAmiActivated()) {
            n = 1038;
        } else {
            n = 14;
        }
        return n;
    }
    
    private static int getAllowedProfiles() {
        int n = 0;
        if (BluetoothHelper.isAmiActivated()) {
            n = 1054;
        } else {
            n = 30;
        }
        return n;
    }
    
    private static int getAllowedProfilesInExternalConnectedScreen() {
        int n = 1054;
        return n;
    }
    
    static {
        DSI_BLUETOOTH_NAME = DSIBluetooth.class.getName();
        BLUETOOTH_LISTENER_NAME = DSIBluetoothListener.class.getName();
        BT_SERVICE_NAME = BluetoothService.class.getName();
        SEARCH_ALL_DEVICES = new int[] { 1024, 262144, 2, 4, 8 };
        SEARCH_ALL_DEVICES_NO_AUDIO = new int[] { 2, 4, 8 };
        SEARCH_ALL_DEVICES_NO_NAD = new int[] { 1024, 262144, 2 };
        SEARCH_ALL_DEVICES_NO_NAD_NO_AUDIO = new int[] { 2 };
        SEARCH_ALL_DEVICES_NO_NAD_NO_PHONE_APP = new int[] { 1024, 262144 };
        SEARCH_ALL_DEVICES_NO_NAD_NO_PHONE_APP_NO_AUDIO = new int[0];
        SEARCH_AUDIO_DEVICES = new int[] { 1024, 262144 };
        SEARCH_MOBILE_DEVICES = new int[] { 2, 4 };
        SEARCH_MOBILE_DEVICES_NO_NAD = new int[] { 2 };
        SEARCH_AUDIO_ACCESSORY_DEVICES = new int[] { 1024, 262144 };
        SEARCH_MOBILE_ACCESSORY_DEVICES = new int[] { 8 };
        SEARCH_MOBILE_ACCESSORY_DEVICES_NO_NAD = new int[0];
        BT_ALLOWED_PROFILES_IN_TRUSTED_LIST = getAllowedProfilesInTrustedList();
        BT_ALLOWED_PROFILES = getAllowedProfiles();
        BT_ALLOWED_PROFILES_EXTERNAL_CONNECTED_SCREEN = getAllowedProfilesInExternalConnectedScreen();
    }
}
