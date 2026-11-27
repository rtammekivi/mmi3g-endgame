/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.addressbook.ADBAddressData
 *  org.dsi.ifc.addressbook.ADBDataSet
 *  org.dsi.ifc.addressbook.ADBEntry
 *  org.dsi.ifc.addressbook.ADBMessagingData
 *  org.dsi.ifc.addressbook.ADBNavigationData
 *  org.dsi.ifc.addressbook.ADBPersonalData
 *  org.dsi.ifc.addressbook.ADBPhoneData
 *  org.dsi.ifc.addressbook.ADBResolvedNumber
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.TransportUtils;
import de.audi.tghu.dsitrace.Transport_navigation;
import org.dsi.ifc.addressbook.ADBAddressData;
import org.dsi.ifc.addressbook.ADBDataSet;
import org.dsi.ifc.addressbook.ADBEntry;
import org.dsi.ifc.addressbook.ADBMessagingData;
import org.dsi.ifc.addressbook.ADBNavigationData;
import org.dsi.ifc.addressbook.ADBPersonalData;
import org.dsi.ifc.addressbook.ADBPhoneData;
import org.dsi.ifc.addressbook.ADBResolvedNumber;

public final class Transport_addressbook
extends TransportUtils {

    public static void packADBAddressData(Buffer buffer, ADBAddressData aDBAddressData) {
        if (aDBAddressData == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.addressbook.ADBAddressData.class.getName());
        buffer.append(":");
        buffer.append(Long.toString(aDBAddressData.addressID));
        buffer.append(":");
        buffer.append(Long.toString(aDBAddressData.addressType));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(aDBAddressData.street));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(aDBAddressData.locality));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(aDBAddressData.country));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(aDBAddressData.postOfficeBox));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(aDBAddressData.region));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(aDBAddressData.postalCode));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(aDBAddressData.unstructured));
        buffer.append("}");
    }

    public static void packADBAddressDataArray(Buffer buffer, ADBAddressData[] aDBAddressDataArray) {
        if (aDBAddressDataArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.addressbook.ADBAddressData.class.getName());
        buffer.append("[]");
        for (int i = 0; i < aDBAddressDataArray.length; ++i) {
            buffer.append(":");
            Transport_addressbook.packADBAddressData(buffer, aDBAddressDataArray[i]);
        }
        buffer.append("}");
    }

    public static void packADBDataSet(Buffer buffer, ADBDataSet aDBDataSet) {
        if (aDBDataSet == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.addressbook.ADBDataSet.class.getName());
        buffer.append(":");
        buffer.append(Long.toString(aDBDataSet.entryID));
        buffer.append(":");
        buffer.append(Integer.toString(aDBDataSet.entryPosition));
        buffer.append(":");
        buffer.append(Long.toString(aDBDataSet.entryType));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(aDBDataSet.generalDescription));
        buffer.append(":");
        buffer.append(Integer.toString(aDBDataSet.voiceTagID));
        buffer.append(":");
        buffer.append(Integer.toString(aDBDataSet.phoneCount));
        buffer.append(":");
        buffer.append(Integer.toString(aDBDataSet.navigable));
        buffer.append(":");
        buffer.append(Integer.toString(aDBDataSet.topDestination));
        buffer.append("}");
    }

    public static void packADBDataSetArray(Buffer buffer, ADBDataSet[] aDBDataSetArray) {
        if (aDBDataSetArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.addressbook.ADBDataSet.class.getName());
        buffer.append("[]");
        for (int i = 0; i < aDBDataSetArray.length; ++i) {
            buffer.append(":");
            Transport_addressbook.packADBDataSet(buffer, aDBDataSetArray[i]);
        }
        buffer.append("}");
    }

    public static void packADBEntry(Buffer buffer, ADBEntry aDBEntry) {
        if (aDBEntry == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.addressbook.ADBEntry.class.getName());
        buffer.append(":");
        buffer.append(Long.toString(aDBEntry.entryID));
        buffer.append(":");
        buffer.append(Long.toString(aDBEntry.entryType));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(aDBEntry.generalDescription));
        buffer.append(":");
        buffer.append(Integer.toString(aDBEntry.voiceTagID));
        buffer.append(":");
        buffer.append(Integer.toString(aDBEntry.preferedNumber));
        buffer.append(":");
        Transport_addressbook.packADBPersonalData(buffer, aDBEntry.personalData);
        buffer.append(":");
        Transport_addressbook.packADBPhoneDataArray(buffer, aDBEntry.phoneData);
        buffer.append(":");
        Transport_addressbook.packADBAddressDataArray(buffer, aDBEntry.addressData);
        buffer.append(":");
        Transport_addressbook.packADBNavigationDataArray(buffer, aDBEntry.navigationData);
        buffer.append(":");
        Transport_addressbook.packADBMessagingDataArray(buffer, aDBEntry.messagingData);
        buffer.append("}");
    }

    public static void packADBEntryArray(Buffer buffer, ADBEntry[] aDBEntryArray) {
        if (aDBEntryArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.addressbook.ADBEntry.class.getName());
        buffer.append("[]");
        for (int i = 0; i < aDBEntryArray.length; ++i) {
            buffer.append(":");
            Transport_addressbook.packADBEntry(buffer, aDBEntryArray[i]);
        }
        buffer.append("}");
    }

    public static void packADBMessagingData(Buffer buffer, ADBMessagingData aDBMessagingData) {
        if (aDBMessagingData == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.addressbook.ADBMessagingData.class.getName());
        buffer.append(":");
        buffer.append(Long.toString(aDBMessagingData.messageID));
        buffer.append(":");
        buffer.append(Long.toString(aDBMessagingData.messageType));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(aDBMessagingData.email));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(aDBMessagingData.url));
        buffer.append("}");
    }

    public static void packADBMessagingDataArray(Buffer buffer, ADBMessagingData[] aDBMessagingDataArray) {
        if (aDBMessagingDataArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.addressbook.ADBMessagingData.class.getName());
        buffer.append("[]");
        for (int i = 0; i < aDBMessagingDataArray.length; ++i) {
            buffer.append(":");
            Transport_addressbook.packADBMessagingData(buffer, aDBMessagingDataArray[i]);
        }
        buffer.append("}");
    }

    public static void packADBNavigationData(Buffer buffer, ADBNavigationData aDBNavigationData) {
        if (aDBNavigationData == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.addressbook.ADBNavigationData.class.getName());
        buffer.append(":");
        buffer.append(Long.toString(aDBNavigationData.naviID));
        buffer.append(":");
        buffer.append(Long.toString(aDBNavigationData.naviType));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(aDBNavigationData.topDestination));
        buffer.append(":");
        Transport_navigation.packLocation(buffer, aDBNavigationData.naviLocation);
        buffer.append(":");
        buffer.append(Long.toString(aDBNavigationData.version));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(aDBNavigationData.geoPosition));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(aDBNavigationData.street));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(aDBNavigationData.locality));
        buffer.append("}");
    }

    public static void packADBNavigationDataArray(Buffer buffer, ADBNavigationData[] aDBNavigationDataArray) {
        if (aDBNavigationDataArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.addressbook.ADBNavigationData.class.getName());
        buffer.append("[]");
        for (int i = 0; i < aDBNavigationDataArray.length; ++i) {
            buffer.append(":");
            Transport_addressbook.packADBNavigationData(buffer, aDBNavigationDataArray[i]);
        }
        buffer.append("}");
    }

    public static void packADBPersonalData(Buffer buffer, ADBPersonalData aDBPersonalData) {
        if (aDBPersonalData == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.addressbook.ADBPersonalData.class.getName());
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(aDBPersonalData.lastName));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(aDBPersonalData.lastNameSnd));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(aDBPersonalData.firstName));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(aDBPersonalData.firstNameSnd));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(aDBPersonalData.organizationName));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(aDBPersonalData.position));
        buffer.append("}");
    }

    public static void packADBPersonalDataArray(Buffer buffer, ADBPersonalData[] aDBPersonalDataArray) {
        if (aDBPersonalDataArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.addressbook.ADBPersonalData.class.getName());
        buffer.append("[]");
        for (int i = 0; i < aDBPersonalDataArray.length; ++i) {
            buffer.append(":");
            Transport_addressbook.packADBPersonalData(buffer, aDBPersonalDataArray[i]);
        }
        buffer.append("}");
    }

    public static void packADBPhoneData(Buffer buffer, ADBPhoneData aDBPhoneData) {
        if (aDBPhoneData == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.addressbook.ADBPhoneData.class.getName());
        buffer.append(":");
        buffer.append(Long.toString(aDBPhoneData.phoneID));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(aDBPhoneData.number));
        buffer.append(":");
        buffer.append(Long.toString(aDBPhoneData.type));
        buffer.append("}");
    }

    public static void packADBPhoneDataArray(Buffer buffer, ADBPhoneData[] aDBPhoneDataArray) {
        if (aDBPhoneDataArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.addressbook.ADBPhoneData.class.getName());
        buffer.append("[]");
        for (int i = 0; i < aDBPhoneDataArray.length; ++i) {
            buffer.append(":");
            Transport_addressbook.packADBPhoneData(buffer, aDBPhoneDataArray[i]);
        }
        buffer.append("}");
    }

    public static void packADBResolvedNumber(Buffer buffer, ADBResolvedNumber aDBResolvedNumber) {
        if (aDBResolvedNumber == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.addressbook.ADBResolvedNumber.class.getName());
        buffer.append(":");
        buffer.append(Long.toString(aDBResolvedNumber.entryID));
        buffer.append(":");
        buffer.append(Long.toString(aDBResolvedNumber.entryType));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(aDBResolvedNumber.generalDescription));
        buffer.append(":");
        buffer.append(Integer.toString(aDBResolvedNumber.voiceTagID));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(aDBResolvedNumber.number));
        buffer.append(":");
        buffer.append(Long.toString(aDBResolvedNumber.type));
        buffer.append("}");
    }

    public static void packADBResolvedNumberArray(Buffer buffer, ADBResolvedNumber[] aDBResolvedNumberArray) {
        if (aDBResolvedNumberArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.addressbook.ADBResolvedNumber.class.getName());
        buffer.append("[]");
        for (int i = 0; i < aDBResolvedNumberArray.length; ++i) {
            buffer.append(":");
            Transport_addressbook.packADBResolvedNumber(buffer, aDBResolvedNumberArray[i]);
        }
        buffer.append("}");
    }

}

