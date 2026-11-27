/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.settings.app.bluetooth;

import de.audi.atip.base.Framework;
import de.audi.atip.log.LogChannel;
import de.audi.atip.sysapp.SysConst;
import de.audi.tghu.settings.app.ModelAccess;
import de.audi.tghu.settings.app.SettingsModelBank;
import de.audi.tghu.settings.app.bluetooth.BluetoothConstants;
import de.audi.tghu.settings.app.bluetooth.BluetoothHMIApplication;
import de.audi.tghu.settings.app.bluetooth.DiscoveredDeviceRow;
import org.dsi.ifc.bluetooth.DiscoveredDevice;

public abstract class BluetoothHelper {
    private static final LogChannel logger = Framework.getLogChannel("App.Bluetooth.Main");

    static void checkNadAndPhoneApplication() {
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        if (BluetoothHelper.isPhoneAppAvailable()) {
            logger.log(10000000, 721198);
            if (BluetoothHelper.isNadAvailable()) {
                logger.log(10000000, 721199);
                settingsModelBank.btHidePhoneItemsChoice.setValue(0);
            } else {
                logger.log(10000000, 721200);
                settingsModelBank.btHidePhoneItemsChoice.setValue(2);
            }
        } else {
            logger.log(10000000, 721201);
            settingsModelBank.btHidePhoneItemsChoice.setValue(3);
        }
    }

    static boolean isNadAvailable() {
        int n = SysConst.getSysConst(56);
        if (n == 1) {
            return true;
        }
        return false;
    }

    static boolean isPhoneAppAvailable() {
        int n = SysConst.getSysConst(24);
        if (n == 1) {
            return true;
        }
        return false;
    }

    public static boolean isAmiActivated() {
        int n = SysConst.getSysConst(59);
        if (n == 1) {
            logger.log(10000000, 721202);
            return true;
        }
        logger.log(10000000, 721203);
        return false;
    }

    public static boolean isHfpActivated() {
        int n = SysConst.getSysConst(55);
        if (n == 1) {
            return true;
        }
        return false;
    }

    public static int[] getAllDevicesFilter() {
        if (!BluetoothHelper.isNadAvailable()) {
            if (!BluetoothHelper.isPhoneAppAvailable()) {
                if (!BluetoothHelper.isAmiActivated()) {
                    logger.log(10000000, 721204);
                    return BluetoothConstants.SEARCH_ALL_DEVICES_NO_NAD_NO_PHONE_APP_NO_AUDIO;
                }
                logger.log(10000000, 721205);
                return BluetoothConstants.SEARCH_ALL_DEVICES_NO_NAD_NO_PHONE_APP;
            }
            if (!BluetoothHelper.isAmiActivated()) {
                logger.log(10000000, 721206);
                return BluetoothConstants.SEARCH_ALL_DEVICES_NO_NAD_NO_AUDIO;
            }
            logger.log(10000000, 721207);
            return BluetoothConstants.SEARCH_ALL_DEVICES_NO_NAD;
        }
        if (!BluetoothHelper.isAmiActivated()) {
            logger.log(10000000, 721208);
            return BluetoothConstants.SEARCH_ALL_DEVICES_NO_AUDIO;
        }
        logger.log(10000000, 721209);
        return BluetoothConstants.SEARCH_ALL_DEVICES;
    }

    public static int[] getAudioDevicesFilter() {
        logger.log(10000000, 721210);
        return BluetoothConstants.SEARCH_AUDIO_DEVICES;
    }

    public static int[] getMobileDevicesFilter() {
        if (!BluetoothHelper.isNadAvailable()) {
            logger.log(10000000, 721211);
            return BluetoothConstants.SEARCH_MOBILE_DEVICES_NO_NAD;
        }
        logger.log(10000000, 721212);
        return BluetoothConstants.SEARCH_MOBILE_DEVICES;
    }

    public static int[] getAudioAccessoryDevicesFilter() {
        logger.log(10000000, 721213);
        return BluetoothConstants.SEARCH_AUDIO_ACCESSORY_DEVICES;
    }

    public static int[] getMobileAccessoryDevicesFilter() {
        logger.log(10000000, 721214);
        if (!BluetoothHelper.isNadAvailable()) {
            logger.log(10000000, 721215);
            return BluetoothConstants.SEARCH_MOBILE_ACCESSORY_DEVICES_NO_NAD;
        }
        logger.log(10000000, 721216);
        return BluetoothConstants.SEARCH_MOBILE_ACCESSORY_DEVICES;
    }

    public static boolean isServiceTypeDisplayed(int n) {
        if (!(BluetoothHelper.isNadAvailable() || n != 4 && n != 8 && n != 16)) {
            logger.log(10000000, 721217, (Object)BluetoothHelper.getProfileName(n));
            return false;
        }
        if (!(BluetoothHelper.isPhoneAppAvailable() || n != 4 && n != 8 && n != 16 && n != 2)) {
            logger.log(10000000, 721218, (Object)BluetoothHelper.getProfileName(n));
            return false;
        }
        logger.log(10000000, 721219, (Object)BluetoothHelper.getProfileName(n));
        return true;
    }

    public static boolean supportsDiscoveredDeviceAvrcpTarget(int[] nArray) {
        for (int i = 0; i < nArray.length; ++i) {
            if (nArray[i] == 262144) {
                logger.log(10000000, 721220);
                return true;
            }
        }
        logger.log(10000000, 721221);
        return false;
    }

    public static boolean supportsDiscoveredDeviceAudioSource(int[] nArray) {
        for (int i = 0; i < nArray.length; ++i) {
            if (nArray[i] == 1024) {
                logger.log(10000000, 721222);
                return true;
            }
        }
        logger.log(10000000, 721223);
        return false;
    }

    public static boolean supportsAvrcpTarget(String string) {
        logger.log(10000000, 721224);
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        int n = settingsModelBank.btSearchList.getLength();
        DiscoveredDeviceRow discoveredDeviceRow = new DiscoveredDeviceRow();
        for (int i = 0; i < n; ++i) {
            settingsModelBank.btSearchList.getRow(i, discoveredDeviceRow.getCells());
            if (discoveredDeviceRow.getDeviceAddress().equals(string)) {
                logger.log(10000000, 721225, (Object)string);
                int[] nArray = discoveredDeviceRow.getServiceList();
                if (nArray != null) {
                    for (int j = 0; j < nArray.length; ++j) {
                        if (nArray[j] == 262144) {
                            logger.log(10000000, 721226, (Object)string);
                            return true;
                        }
                    }
                }
            }
        }
        logger.log(10000000, 721227, (Object)string);
        return false;
    }

    public static String formatPin(String string) {
        logger.log(10000000, 721228, (Object)string);
        StringBuffer stringBuffer = new StringBuffer(20);
        for (int i = 0; i < string.length(); ++i) {
            if (i % 4 == 0 && i != 0) {
                stringBuffer.append(" ");
            }
            stringBuffer.append(string.charAt(i));
        }
        return stringBuffer.toString();
    }

    static String removeSpaces(String string) {
        logger.log(10000000, 721229, (Object)string);
        StringBuffer stringBuffer = new StringBuffer(string.length());
        for (int i = 0; i < string.length(); ++i) {
            if (string.charAt(i) != ' ') {
                stringBuffer.append(string.charAt(i));
            }
        }
        return stringBuffer.toString();
    }

    static void checkDisableDeviceConDiscon(boolean bl, boolean bl2) {
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        if (bl) {
            logger.log(10000000, 721230);
            settingsModelBank.btDisableConnectDisconnectChoice.setValue(3);
        } else if (bl2) {
            logger.log(10000000, 721231);
            settingsModelBank.btDeviceDetailDisableConnectChoice.setValue(1);
            settingsModelBank.btDeviceDetailDisableDisconnectChoice.setValue(0);
        } else {
            logger.log(10000000, 721232);
            settingsModelBank.btDeviceDetailDisableDisconnectChoice.setValue(1);
            settingsModelBank.btDeviceDetailDisableConnectChoice.setValue(0);
        }
    }

    static void checkDisableDeviceConDisconProfileEnabled(boolean bl, boolean bl2, boolean bl3) {
        logger.log(10000000, 721233);
        BluetoothHelper.checkDisableDeviceConDiscon(bl, bl2);
        if (bl3) {
            logger.log(10000000, 721234);
        } else {
            logger.log(10000000, 721235);
            SettingsModelBank settingsModelBank = ModelAccess.getModels();
            settingsModelBank.btDeviceDetailDisableConnectChoice.setValue(1);
            settingsModelBank.btDeviceDetailDisableDisconnectChoice.setValue(1);
        }
    }

    static boolean checkProfile(String string, int[] nArray, int n) {
        logger.log(10000000, 721236, (Object)string, (Object)BluetoothHelper.intArrayToString(nArray));
        logger.log(10000000, 721237, (Object)Integer.toBinaryString(n));
        for (int i = 0; i < nArray.length; ++i) {
            if ((n & nArray[i]) == nArray[i]) {
                logger.log(10000000, 721238, (Object)Integer.toBinaryString(nArray[i]));
                return true;
            }
        }
        logger.log(10000000, 721239, (Object)string);
        return false;
    }

    static boolean checkProfile(String string, int[] nArray, int[] nArray2) {
        logger.log(10000000, 721240, (Object)BluetoothHelper.intArrayToString(nArray));
        logger.log(10000000, 721241, (Object)BluetoothHelper.intArrayToString(nArray2));
        for (int i = 0; i < nArray.length; ++i) {
            for (int j = 0; j < nArray2.length; ++j) {
                if (nArray[i] == nArray2[j]) {
                    logger.log(10000000, 721242, (Object)BluetoothHelper.getProfileName(nArray2[j]));
                    return true;
                }
            }
        }
        logger.log(10000000, 721239, (Object)string);
        return false;
    }

    public static boolean filterProfile(final DiscoveredDevice discoveredDevice, final int[] array, final int[] array2, final int n) {
        BluetoothHelper.logger.log(10000000, 721243, intArrayToString(array));
        BluetoothHelper.logger.log(10000000, 721244, intArrayToString(array2));
        BluetoothHelper.logger.log(10000000, 721245, Integer.toBinaryString(n));
        int n2 = 0;
        int length = array.length;
        for (int i = 0; i < array.length; ++i) {
            for (int j = 0; j < array2.length; ++j) {
                if (array[i] == array2[j]) {
                    BluetoothHelper.logger.log(10000000, 721246, getProfileName(array2[j]), Integer.toBinaryString(array2[j]));
                    if ((array[i] & n) == array[i]) {
                        BluetoothHelper.logger.log(10000000, 721247, getProfileName(array2[j]));
                        if (array[i] == 1024) {
                            if (supportsDiscoveredDeviceAvrcpTarget(array)) {
                                BluetoothHelper.logger.log(10000000, 721248);
                                n2 = 1;
                            }
                            else {
                                BluetoothHelper.logger.log(10000000, 721249);
                                n2 = 0;
                            }
                        }
                        else if (array[i] == 262144) {
                            if (supportsDiscoveredDeviceAudioSource(array)) {
                                BluetoothHelper.logger.log(10000000, 721250);
                                n2 = 1;
                            }
                            else {
                                BluetoothHelper.logger.log(10000000, 721251);
                                n2 = 0;
                            }
                        }
                        else {
                            n2 = 1;
                        }
                    }
                }
            }
            if (n2 == 0) {
                BluetoothHelper.logger.log(10000000, 721252, getProfileName(array[i]));
                array[i] = -1;
                --length;
            }
            n2 = 0;
        }
        for (int k = 0; k < array.length; ++k) {
            if (array[k] == 262144) {
                array[k] = -1;
                --length;
            }
        }
        final int[] serviceList = new int[length];
        int n3 = 0;
        for (int l = 0; l < array.length; ++l) {
            if (array[l] == -1) {
                continue;
            }
            serviceList[n3] = array[l];
            ++n3;
        }
        BluetoothHelper.logger.log(10000000, 721253, intArrayToString(serviceList));
        discoveredDevice.ServiceList = serviceList;
        if (serviceList.length > 0) {
            return true;
        }
        return false;
    }

    static String intArrayToString(int[] nArray) {
        StringBuffer stringBuffer = new StringBuffer(100);
        stringBuffer.append("(");
        for (int i = 0; i < nArray.length; ++i) {
            stringBuffer.append(BluetoothHelper.getProfileName(nArray[i]));
            if (!(i >= nArray.length - 1)) {
                stringBuffer.append(", ");
            }
        }
        stringBuffer.append(")");
        return stringBuffer.toString();
    }

    public static String getProfileNameFromHMIService(int n, BluetoothHMIApplication bluetoothHMIApplication) {
        switch (n) {
            case 2: {
                return bluetoothHMIApplication.getText(117002);
            }
            case 4: {
                return bluetoothHMIApplication.getText(117003);
            }
            case 8: {
                return bluetoothHMIApplication.getText(117001);
            }
            case 16: {
                return bluetoothHMIApplication.getText(117000);
            }
        }
        return BluetoothHelper.getProfileName(n);
    }

    public static String getProfileName(int n) {
        switch (n) {
            case 1: {
                return "Unspecified";
            }
            case 0x1FFFFF: {
                return "All";
            }
            case 2: {
                return "Telephony HFP";
            }
            case 0x100000: {
                return "Telephony HFP_HF";
            }
            case 4: {
                return "Telephony SIMAP";
            }
            case 8: {
                return "Telephony Headset";
            }
            case 16: {
                return "Telephony Handset";
            }
            case 32: {
                return "Phonebook";
            }
            case 64: {
                return "Object Push Client";
            }
            case 128: {
                return "SyncML";
            }
            case 256: {
                return "Dun Client";
            }
            case 512: {
                return "Dun Server";
            }
            case 1024: {
                return "Audio Source";
            }
            case 2048: {
                return "Audio Sink";
            }
            case 4096: {
                return "HID";
            }
            case 8192: {
                return "BIP";
            }
            case 16384: {
                return "FTP";
            }
            case 32768: {
                return "PAN";
            }
            case 65536: {
                return "Object Push Server";
            }
            case 131072: {
                return "SPP";
            }
            case 262144: {
                return "AVRCP Target";
            }
            case 524288: {
                return "AVRCP Controller";
            }
        }
        return "Unknown-" + n;
    }

    public static int getProfileNameAsInt(int n) {
        switch (n) {
            case 2: {
                return 0;
            }
            case 4: {
                return 1;
            }
            case 1024: {
                return 2;
            }
            case 8: {
                return 3;
            }
        }
        return 100;
    }

    public static int getIconForProfile(int n) {
        switch (n) {
            case 2: {
                return 2;
            }
            case 0x100000: {
                return 2;
            }
            case 4: {
                return 3;
            }
            case 8: {
                return 4;
            }
            case 16: {
                return 5;
            }
            case 1024: {
                return 6;
            }
        }
        return n;
    }

    public static int getSortId(int n) {
        switch (n) {
            case 4: {
                return 1;
            }
            case 2: {
                return 2;
            }
            case 8: {
                return 3;
            }
            case 1024: {
                return 4;
            }
        }
        return 5;
    }
}

