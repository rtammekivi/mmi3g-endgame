/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.sms.SMData
 *  org.dsi.ifc.sms.SMDateTime
 *  org.dsi.ifc.sms.SMListEntry
 *  org.dsi.ifc.sms.SMSSettings
 *  org.dsi.ifc.sms.SMStatusReportData
 *  org.dsi.ifc.sms.SMStorage
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.TransportUtils;
import org.dsi.ifc.sms.SMData;
import org.dsi.ifc.sms.SMDateTime;
import org.dsi.ifc.sms.SMListEntry;
import org.dsi.ifc.sms.SMSSettings;
import org.dsi.ifc.sms.SMStatusReportData;
import org.dsi.ifc.sms.SMStorage;

public final class Transport_sms
extends TransportUtils {

    public static void packSMData(Buffer buffer, SMData sMData) {
        if (sMData == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.sms.SMData.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(sMData.location));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(sMData.phoneNumber));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(sMData.matchedName));
        buffer.append(":");
        buffer.append(Integer.toString(sMData.type));
        buffer.append(":");
        buffer.append(Integer.toString(sMData.status));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(sMData.text));
        buffer.append(":");
        Transport_sms.packSMDateTime(buffer, sMData.dateTime);
        buffer.append(":");
        buffer.append(Short.toString(sMData.reference));
        buffer.append(":");
        buffer.append(Short.toString(sMData.concatNrMsgs));
        buffer.append(":");
        buffer.append(Short.toString(sMData.concatIndex));
        buffer.append("}");
    }

    public static void packSMDataArray(Buffer buffer, SMData[] sMDataArray) {
        if (sMDataArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.sms.SMData.class.getName());
        buffer.append("[]");
        for (int i = 0; i < sMDataArray.length; ++i) {
            buffer.append(":");
            Transport_sms.packSMData(buffer, sMDataArray[i]);
        }
        buffer.append("}");
    }

    public static void packSMDateTime(Buffer buffer, SMDateTime sMDateTime) {
        if (sMDateTime == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.sms.SMDateTime.class.getName());
        buffer.append(":");
        buffer.append(Short.toString(sMDateTime.year));
        buffer.append(":");
        buffer.append(Short.toString(sMDateTime.month));
        buffer.append(":");
        buffer.append(Short.toString(sMDateTime.day));
        buffer.append(":");
        buffer.append(Short.toString(sMDateTime.hour));
        buffer.append(":");
        buffer.append(Short.toString(sMDateTime.minute));
        buffer.append(":");
        buffer.append(Short.toString(sMDateTime.second));
        buffer.append("}");
    }

    public static void packSMDateTimeArray(Buffer buffer, SMDateTime[] sMDateTimeArray) {
        if (sMDateTimeArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.sms.SMDateTime.class.getName());
        buffer.append("[]");
        for (int i = 0; i < sMDateTimeArray.length; ++i) {
            buffer.append(":");
            Transport_sms.packSMDateTime(buffer, sMDateTimeArray[i]);
        }
        buffer.append("}");
    }

    public static void packSMListEntry(Buffer buffer, SMListEntry sMListEntry) {
        if (sMListEntry == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.sms.SMListEntry.class.getName());
        buffer.append(":");
        buffer.append(Long.toString(sMListEntry.identifier));
        buffer.append(":");
        buffer.append(Integer.toString(sMListEntry.location));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(sMListEntry.phoneNumber));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(sMListEntry.matchedName));
        buffer.append(":");
        buffer.append(Integer.toString(sMListEntry.type));
        buffer.append(":");
        buffer.append(Integer.toString(sMListEntry.status));
        buffer.append(":");
        Transport_sms.packSMDateTime(buffer, sMListEntry.dateTime);
        buffer.append(":");
        buffer.append(Short.toString(sMListEntry.reference));
        buffer.append(":");
        buffer.append(Short.toString(sMListEntry.concatNrMsgs));
        buffer.append(":");
        buffer.append(Short.toString(sMListEntry.concatIndex));
        buffer.append("}");
    }

    public static void packSMListEntryArray(Buffer buffer, SMListEntry[] sMListEntryArray) {
        if (sMListEntryArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.sms.SMListEntry.class.getName());
        buffer.append("[]");
        for (int i = 0; i < sMListEntryArray.length; ++i) {
            buffer.append(":");
            Transport_sms.packSMListEntry(buffer, sMListEntryArray[i]);
        }
        buffer.append("}");
    }

    public static void packSMSSettings(Buffer buffer, SMSSettings sMSSettings) {
        if (sMSSettings == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.sms.SMSSettings.class.getName());
        buffer.append(":");
        buffer.append(Short.toString(sMSSettings.validity));
        buffer.append(":");
        buffer.append(Integer.toString(sMSSettings.deliveryReport));
        buffer.append(":");
        buffer.append(Integer.toString(sMSSettings.storeSMOnSend));
        buffer.append("}");
    }

    public static void packSMSSettingsArray(Buffer buffer, SMSSettings[] sMSSettingsArray) {
        if (sMSSettingsArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.sms.SMSSettings.class.getName());
        buffer.append("[]");
        for (int i = 0; i < sMSSettingsArray.length; ++i) {
            buffer.append(":");
            Transport_sms.packSMSSettings(buffer, sMSSettingsArray[i]);
        }
        buffer.append("}");
    }

    public static void packSMStatusReportData(Buffer buffer, SMStatusReportData sMStatusReportData) {
        if (sMStatusReportData == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.sms.SMStatusReportData.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(sMStatusReportData.location));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(sMStatusReportData.destinationNumber));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(sMStatusReportData.matchedName));
        buffer.append(":");
        buffer.append(Integer.toString(sMStatusReportData.messageStatus));
        buffer.append(":");
        buffer.append(Integer.toString(sMStatusReportData.deliveryStatus));
        buffer.append(":");
        Transport_sms.packSMDateTime(buffer, sMStatusReportData.sendDateTime);
        buffer.append(":");
        Transport_sms.packSMDateTime(buffer, sMStatusReportData.deliverDateTime);
        buffer.append("}");
    }

    public static void packSMStatusReportDataArray(Buffer buffer, SMStatusReportData[] sMStatusReportDataArray) {
        if (sMStatusReportDataArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.sms.SMStatusReportData.class.getName());
        buffer.append("[]");
        for (int i = 0; i < sMStatusReportDataArray.length; ++i) {
            buffer.append(":");
            Transport_sms.packSMStatusReportData(buffer, sMStatusReportDataArray[i]);
        }
        buffer.append("}");
    }

    public static void packSMStorage(Buffer buffer, SMStorage sMStorage) {
        if (sMStorage == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.sms.SMStorage.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(sMStorage.location));
        buffer.append(":");
        buffer.append(Integer.toString(sMStorage.numStoredSM));
        buffer.append(":");
        buffer.append(Integer.toString(sMStorage.maxNumSM));
        buffer.append("}");
    }

    public static void packSMStorageArray(Buffer buffer, SMStorage[] sMStorageArray) {
        if (sMStorageArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.sms.SMStorage.class.getName());
        buffer.append("[]");
        for (int i = 0; i < sMStorageArray.length; ++i) {
            buffer.append(":");
            Transport_sms.packSMStorage(buffer, sMStorageArray[i]);
        }
        buffer.append("}");
    }

}

