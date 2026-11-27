/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.addressbook.app.common;

import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.log.LogChannel;
import de.audi.atip.sysapp.SysConst;
import org.dsi.ifc.addressbook.ADBAddressData;
import org.dsi.ifc.addressbook.ADBEntry;
import org.dsi.ifc.addressbook.ADBMessagingData;
import org.dsi.ifc.addressbook.ADBNavigationData;
import org.dsi.ifc.addressbook.ADBPersonalData;
import org.dsi.ifc.addressbook.ADBPhoneData;
import org.dsi.ifc.navigation.Location;
import de.audi.tghu.tuner.ifc.ISimpleTuner;
import org.dsi.ifc.navigation.DSINavigation;

public class ADBUtils {
    public static String woNull(String string) {
        return string == null ? "" : string;
    }

    public static boolean isEmpty(String string) {
        return string == null || string.length() == 0;
    }

    public static void checkAndFixADBEntry(ADBEntry aDBEntry, LogChannel logChannel) {
        if (aDBEntry.messagingData == null || aDBEntry.messagingData.length != 1) {
            logChannel.log(10000, 458919);
            aDBEntry.messagingData = new ADBMessagingData[]{new ADBMessagingData(0L, 0L, "", "")};
        }
        if (aDBEntry.personalData == null) {
            logChannel.log(10000, 458920);
            aDBEntry.personalData = new ADBPersonalData("", "", "", "", "", "");
        }
        if (aDBEntry.navigationData == null || aDBEntry.navigationData.length != 2) {
            logChannel.log(10000, 458921);
            aDBEntry.navigationData = new ADBNavigationData[]{new ADBNavigationData(0L, 0L, false, new Location(), 0L, "", "", ""), new ADBNavigationData(0L, 0L, false, new Location(), 0L, "", "", "")};
        }
        if (aDBEntry.addressData == null || aDBEntry.addressData.length != 2) {
            logChannel.log(10000, 458922);
            aDBEntry.addressData = new ADBAddressData[]{new ADBAddressData(0L, 0L, "", "", "", "", "", "", ""), new ADBAddressData(0L, 0L, "", "", "", "", "", "", "")};
        }
        if (aDBEntry.phoneData == null || aDBEntry.phoneData.length != 5) {
            logChannel.log(10000, 458923);
            aDBEntry.phoneData = new ADBPhoneData[]{new ADBPhoneData(0L, "", 0L), new ADBPhoneData(0L, "", 0L), new ADBPhoneData(0L, "", 0L), new ADBPhoneData(0L, "", 0L), new ADBPhoneData(0L, "", 0L)};
        }
        ADBUtils.makePreferredNumberFirst(aDBEntry);
        ADBUtils.packPhoneNumbers(aDBEntry);
    }

    public static ADBEntry createNewADBEntry() {
        ADBEntry aDBEntry = new ADBEntry();
        aDBEntry.entryID = 0L;
        aDBEntry.preferedNumber = -1;
        aDBEntry.voiceTagID = -1;
        aDBEntry.messagingData = new ADBMessagingData[]{new ADBMessagingData(0L, 0L, "", "")};
        aDBEntry.personalData = new ADBPersonalData("", "", "", "", "", "");
        aDBEntry.navigationData = new ADBNavigationData[]{new ADBNavigationData(0L, 32L, false, new Location(), 0L, "", "", ""), new ADBNavigationData(0L, 16L, false, new Location(), 0L, "", "", "")};
        aDBEntry.addressData = new ADBAddressData[]{new ADBAddressData(0L, 32L, "", "", "", "", "", "", ""), new ADBAddressData(0L, 16L, "", "", "", "", "", "", "")};
        aDBEntry.phoneData = new ADBPhoneData[]{new ADBPhoneData(0L, "", 0L), new ADBPhoneData(0L, "", 0L), new ADBPhoneData(0L, "", 0L), new ADBPhoneData(0L, "", 0L), new ADBPhoneData(0L, "", 0L)};
        return aDBEntry;
    }

    private static void makePreferredNumberFirst(ADBEntry aDBEntry) {
        if (aDBEntry.preferedNumber == -1 || aDBEntry.preferedNumber == 0) {
            return;
        }
        String string = aDBEntry.phoneData[0].number;
        long l = aDBEntry.phoneData[0].type;
        aDBEntry.phoneData[0].number = aDBEntry.phoneData[aDBEntry.preferedNumber].number;
        aDBEntry.phoneData[0].type = aDBEntry.phoneData[aDBEntry.preferedNumber].type;
        aDBEntry.phoneData[aDBEntry.preferedNumber].number = string;
        aDBEntry.phoneData[aDBEntry.preferedNumber].type = l;
        aDBEntry.preferedNumber = 0;
    }

    private static void packPhoneNumbers(ADBEntry aDBEntry) {
        ADBPhoneData[] aDBPhoneDataArray = aDBEntry.phoneData;
        ADBPhoneData[] aDBPhoneDataArray2 = new ADBPhoneData[aDBPhoneDataArray.length];
        int n;
        for (n = 0; n < aDBPhoneDataArray2.length; ++n) {
            aDBPhoneDataArray2[n] = new ADBPhoneData();
            aDBPhoneDataArray2[n].number = "";
            aDBPhoneDataArray2[n].type = 0L;
        }
        n = 0;
        for (int i = 0; i < aDBPhoneDataArray.length; ++i) {
            if (!ADBUtils.isEmpty(aDBPhoneDataArray[i].number)) {
                aDBPhoneDataArray2[n].number = aDBPhoneDataArray[i].number;
                aDBPhoneDataArray2[n].type = aDBPhoneDataArray[i].type;
                ++n;
            }
        }
        aDBEntry.phoneData = aDBPhoneDataArray2;
    }

    public static int getIconTypeForPhoneNumber(int n) {
        int n2 = n & 0x1FF8;
        int n3 = n & 6;
        switch (n2) {
            case 64: 
            case 72: 
            case 1088: 
            case 1096: {
                switch (n3) {
                    case 4: {
                        return 4;
                    }
                    case 2: {
                        return 5;
                    }
                }
                return 3;
            }
            case 8: 
            case 1032: 
            case 2048: 
            case 2056: {
                switch (n3) {
                    case 4: {
                        return 1;
                    }
                    case 2: {
                        return 2;
                    }
                }
                return 0;
            }
            case 16: 
            case 24: 
            case 80: 
            case 1040: 
            case 1048: 
            case 1104: 
            case 2064: 
            case 2072: {
                switch (n3) {
                    case 4: {
                        return 7;
                    }
                    case 2: {
                        return 8;
                    }
                }
                return 6;
            }
        }
        switch (n3) {
            case 4: {
                return 10;
            }
            case 2: {
                return 11;
            }
        }
        return 9;
    }

    public static int getIconTypeForPhoneNumber(ADBPhoneData aDBPhoneData) {
        return ADBUtils.getIconTypeForPhoneNumber((int)aDBPhoneData.getType());
    }

    public static long setPhoneTypeFromModelType(long l, int n, LogChannel logChannel) {
        long l2 = l & 0x1FF8L;
        switch (n) {
            case 0: {
                l2 |= 2L;
                break;
            }
            case 1: {
                l2 |= 4L;
                break;
            }
            case 2: {
                l2 |= 0L;
                break;
            }
            default: {
                logChannel.log(10000, 458924, (long)n);
            }
        }
        return l2;
    }

    public static long setPhoneTypeFromModelCategory(long l, int n, LogChannel logChannel) {
        long l2 = l & 6L;
        switch (n) {
            case 0: {
                l2 |= 8L;
                break;
            }
            case 1: {
                l2 |= 0x40L;
                break;
            }
            case 2: {
                l2 |= 0x10L;
                break;
            }
            case 3: {
                l2 |= 0L;
                break;
            }
            default: {
                logChannel.log(10000, 458925, (long)n);
            }
        }
        return l2;
    }

    public static int getModelCategoryFromEntryPhoneType(int n) {
        int n2 = n & 0x1FF8;
        switch (n2) {
            case 64: 
            case 72: 
            case 1088: 
            case 1096: {
                return 1;
            }
            case 8: 
            case 1032: 
            case 2048: 
            case 2056: {
                return 0;
            }
            case 16: 
            case 24: 
            case 80: 
            case 1040: 
            case 1048: 
            case 1104: 
            case 2064: 
            case 2072: {
                return 2;
            }
        }
        return 3;
    }

    public static int getModelTypeFromEntryPhoneType(int n) {
        int n2 = n & 6;
        switch (n2) {
            case 2: {
                return 0;
            }
            case 4: {
                return 1;
            }
        }
        return 2;
    }

    public static void fillTelNumberList(ADBEntry aDBEntry, ListModelApp listModelApp) {
        listModelApp.clear();
        for (int i = 0; i < 5; ++i) {
            if (ADBUtils.isEmpty(aDBEntry.phoneData[i].number)) {
                break;
            }
            listModelApp.addRow(new ListCell[]{new IntegerListCell(ADBUtils.getIconTypeForPhoneNumber(aDBEntry.phoneData[i])), new TextListCell(aDBEntry.phoneData[i].number)});
        }
    }

    public static String getTelNumberFromTelNumberList(ListModelApp listModelApp, int n) {
        return ((TextListCell)listModelApp.getCell(n, 1)).getText();
    }

    public static boolean isEmptyLocation(Location location) {
        return location == null || location.getLocation() == null || location.getLocation().length == 0;
    }

    public static int getEntryTypeChoiceModelValue(int n) {
        switch (n) {
            case 0: {
                return 1;
            }
            case 1: {
                return 0;
            }
            case 2: {
                return 2;
            }
        }
        return 0;
    }

    public static boolean hasAddressChanged(ADBAddressData aDBAddressData, ADBAddressData aDBAddressData2, LogChannel logChannel) {
        try {
            if (!aDBAddressData.street.equals(aDBAddressData2.street)) {
                return true;
            }
            if (!aDBAddressData.locality.equals(aDBAddressData2.locality)) {
                return true;
            }
            if (!aDBAddressData.country.equals(aDBAddressData2.country)) {
                return true;
            }
            if (!aDBAddressData.postOfficeBox.equals(aDBAddressData2.postOfficeBox)) {
                return true;
            }
            if (!aDBAddressData.region.equals(aDBAddressData2.region)) {
                return true;
            }
            if (!aDBAddressData.postalCode.equals(aDBAddressData2.postalCode)) {
                return true;
            }
        }
        catch (NullPointerException nullPointerException) {
            logChannel.log(10000, 458926);
            return true;
        }
        return false;
    }

    public static boolean isAddressSet(ADBAddressData aDBAddressData) {
        return aDBAddressData.street != null && aDBAddressData.street.length() > 0 || aDBAddressData.locality != null && aDBAddressData.locality.length() > 0 || aDBAddressData.country != null && aDBAddressData.country.length() > 0 || aDBAddressData.postOfficeBox != null && aDBAddressData.postOfficeBox.length() > 0 || aDBAddressData.region != null && aDBAddressData.region.length() > 0 || aDBAddressData.postalCode != null && aDBAddressData.postalCode.length() > 0;
    }

    public static boolean hasPostalAddressForDisplayInAdrDetailScreen(ADBAddressData aDBAddressData) {
        if (isEmpty(aDBAddressData.locality) && isEmpty(aDBAddressData.street) && isEmpty(aDBAddressData.postalCode)) {
            return false;
        }
        return true;
    }

    public static String getFirstDisplayLineOfPostalAddress(ADBAddressData aDBAddressData) {
        return ADBUtils.woNull(aDBAddressData.street);
    }

    public static String getSecondDisplayLineOfPostalAddress(ADBAddressData aDBAddressData) {
        StringBuffer stringBuffer = new StringBuffer();
        if (SysConst.getSysConst(29) == 1) {
            if (!ADBUtils.isEmpty(aDBAddressData.locality)) {
                stringBuffer.append(aDBAddressData.locality);
                if (!ADBUtils.isEmpty(aDBAddressData.region) || !ADBUtils.isEmpty(aDBAddressData.postalCode)) {
                    stringBuffer.append(", ");
                }
            }
            if (!ADBUtils.isEmpty(aDBAddressData.region)) {
                stringBuffer.append(aDBAddressData.region);
                stringBuffer.append(" ");
            }
            if (!ADBUtils.isEmpty(aDBAddressData.postalCode)) {
                stringBuffer.append(aDBAddressData.postalCode);
            }
        } else {
            if (!ADBUtils.isEmpty(aDBAddressData.postalCode)) {
                stringBuffer.append(aDBAddressData.postalCode);
                stringBuffer.append(" ");
            }
            if (!ADBUtils.isEmpty(aDBAddressData.locality)) {
                stringBuffer.append(aDBAddressData.locality);
            }
        }
        return stringBuffer.toString();
    }
}

