/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.mediarecorder.ACTIVE_MEDIA
 *  org.dsi.ifc.mediarecorder.DatabaseSpace
 *  org.dsi.ifc.mediarecorder.DeletionStatus
 *  org.dsi.ifc.mediarecorder.DeviceInfo
 *  org.dsi.ifc.mediarecorder.FormatStatus
 *  org.dsi.ifc.mediarecorder.ImportStatus
 *  org.dsi.ifc.mediarecorder.ListEntry
 *  org.dsi.ifc.mediarecorder.MediaInfo
 *  org.dsi.ifc.mediarecorder.RecordingLength
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.TransportUtils;
import org.dsi.ifc.mediarecorder.ACTIVE_MEDIA;
import org.dsi.ifc.mediarecorder.DatabaseSpace;
import org.dsi.ifc.mediarecorder.DeletionStatus;
import org.dsi.ifc.mediarecorder.DeviceInfo;
import org.dsi.ifc.mediarecorder.FormatStatus;
import org.dsi.ifc.mediarecorder.ImportStatus;
import org.dsi.ifc.mediarecorder.ListEntry;
import org.dsi.ifc.mediarecorder.MediaInfo;
import org.dsi.ifc.mediarecorder.RecordingLength;

public final class Transport_mediarecorder
extends TransportUtils {

    public static void packACTIVE_MEDIA(Buffer buffer, ACTIVE_MEDIA aCTIVE_MEDIA) {
        if (aCTIVE_MEDIA == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.mediarecorder.ACTIVE_MEDIA.class.getName());
        buffer.append(":");
        buffer.append(Long.toString(aCTIVE_MEDIA.deviceID));
        buffer.append(":");
        buffer.append(Long.toString(aCTIVE_MEDIA.mediaID));
        buffer.append("}");
    }

    public static void packACTIVE_MEDIAArray(Buffer buffer, ACTIVE_MEDIA[] aCTIVE_MEDIAArray) {
        if (aCTIVE_MEDIAArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.mediarecorder.ACTIVE_MEDIA.class.getName());
        buffer.append("[]");
        for (int i = 0; i < aCTIVE_MEDIAArray.length; ++i) {
            buffer.append(":");
            Transport_mediarecorder.packACTIVE_MEDIA(buffer, aCTIVE_MEDIAArray[i]);
        }
        buffer.append("}");
    }

    public static void packDatabaseSpace(Buffer buffer, DatabaseSpace databaseSpace) {
        if (databaseSpace == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.mediarecorder.DatabaseSpace.class.getName());
        buffer.append(":");
        buffer.append(Long.toString(databaseSpace.size));
        buffer.append(":");
        buffer.append(Long.toString(databaseSpace.sizeAvail));
        buffer.append(":");
        buffer.append(Long.toString(databaseSpace.maxEntries));
        buffer.append(":");
        buffer.append(Long.toString(databaseSpace.numEntries));
        buffer.append("}");
    }

    public static void packDatabaseSpaceArray(Buffer buffer, DatabaseSpace[] databaseSpaceArray) {
        if (databaseSpaceArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.mediarecorder.DatabaseSpace.class.getName());
        buffer.append("[]");
        for (int i = 0; i < databaseSpaceArray.length; ++i) {
            buffer.append(":");
            Transport_mediarecorder.packDatabaseSpace(buffer, databaseSpaceArray[i]);
        }
        buffer.append("}");
    }

    public static void packDeletionStatus(Buffer buffer, DeletionStatus deletionStatus) {
        if (deletionStatus == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.mediarecorder.DeletionStatus.class.getName());
        buffer.append(":");
        Transport_mediarecorder.packListEntry(buffer, deletionStatus.entry);
        buffer.append(":");
        buffer.append(Integer.toString(deletionStatus.status));
        buffer.append("}");
    }

    public static void packDeletionStatusArray(Buffer buffer, DeletionStatus[] deletionStatusArray) {
        if (deletionStatusArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.mediarecorder.DeletionStatus.class.getName());
        buffer.append("[]");
        for (int i = 0; i < deletionStatusArray.length; ++i) {
            buffer.append(":");
            Transport_mediarecorder.packDeletionStatus(buffer, deletionStatusArray[i]);
        }
        buffer.append("}");
    }

    public static void packDeviceInfo(Buffer buffer, DeviceInfo deviceInfo) {
        if (deviceInfo == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.mediarecorder.DeviceInfo.class.getName());
        buffer.append(":");
        buffer.append(Long.toString(deviceInfo.deviceID));
        buffer.append(":");
        buffer.append(Integer.toString(deviceInfo.deviceType));
        buffer.append(":");
        buffer.append(Integer.toString(deviceInfo.resources));
        buffer.append(":");
        buffer.append(Integer.toString(deviceInfo.numSlots));
        buffer.append(":");
        buffer.append(Integer.toString(deviceInfo.flags));
        buffer.append("}");
    }

    public static void packDeviceInfoArray(Buffer buffer, DeviceInfo[] deviceInfoArray) {
        if (deviceInfoArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.mediarecorder.DeviceInfo.class.getName());
        buffer.append("[]");
        for (int i = 0; i < deviceInfoArray.length; ++i) {
            buffer.append(":");
            Transport_mediarecorder.packDeviceInfo(buffer, deviceInfoArray[i]);
        }
        buffer.append("}");
    }

    public static void packFormatStatus(Buffer buffer, FormatStatus formatStatus) {
        if (formatStatus == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.mediarecorder.FormatStatus.class.getName());
        buffer.append(":");
        buffer.append(Long.toString(formatStatus.deviceID));
        buffer.append(":");
        buffer.append(Long.toString(formatStatus.mediaID));
        buffer.append(":");
        buffer.append(Integer.toString(formatStatus.formatStatus));
        buffer.append("}");
    }

    public static void packFormatStatusArray(Buffer buffer, FormatStatus[] formatStatusArray) {
        if (formatStatusArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.mediarecorder.FormatStatus.class.getName());
        buffer.append("[]");
        for (int i = 0; i < formatStatusArray.length; ++i) {
            buffer.append(":");
            Transport_mediarecorder.packFormatStatus(buffer, formatStatusArray[i]);
        }
        buffer.append("}");
    }

    public static void packImportStatus(Buffer buffer, ImportStatus importStatus) {
        if (importStatus == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.mediarecorder.ImportStatus.class.getName());
        buffer.append(":");
        Transport_mediarecorder.packListEntry(buffer, importStatus.entry);
        buffer.append(":");
        buffer.append(Integer.toString(importStatus.status));
        buffer.append("}");
    }

    public static void packImportStatusArray(Buffer buffer, ImportStatus[] importStatusArray) {
        if (importStatusArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.mediarecorder.ImportStatus.class.getName());
        buffer.append("[]");
        for (int i = 0; i < importStatusArray.length; ++i) {
            buffer.append(":");
            Transport_mediarecorder.packImportStatus(buffer, importStatusArray[i]);
        }
        buffer.append("}");
    }

    public static void packListEntry(Buffer buffer, ListEntry listEntry) {
        if (listEntry == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.mediarecorder.ListEntry.class.getName());
        buffer.append(":");
        buffer.append(Long.toString(listEntry.entryID));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(listEntry.filename));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(listEntry.title));
        buffer.append(":");
        buffer.append(Integer.toString(listEntry.contentType));
        buffer.append(":");
        buffer.append(Integer.toString(listEntry.secLength));
        buffer.append(":");
        buffer.append(Integer.toString(listEntry.flags));
        buffer.append("}");
    }

    public static void packListEntryArray(Buffer buffer, ListEntry[] listEntryArray) {
        if (listEntryArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.mediarecorder.ListEntry.class.getName());
        buffer.append("[]");
        for (int i = 0; i < listEntryArray.length; ++i) {
            buffer.append(":");
            Transport_mediarecorder.packListEntry(buffer, listEntryArray[i]);
        }
        buffer.append("}");
    }

    public static void packMediaInfo(Buffer buffer, MediaInfo mediaInfo) {
        if (mediaInfo == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.mediarecorder.MediaInfo.class.getName());
        buffer.append(":");
        buffer.append(Long.toString(mediaInfo.deviceID));
        buffer.append(":");
        buffer.append(Long.toString(mediaInfo.mediaID));
        buffer.append(":");
        buffer.append(Integer.toString(mediaInfo.mediaType));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(mediaInfo.uniqueMediaID));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(mediaInfo.name));
        buffer.append(":");
        buffer.append(Integer.toString(mediaInfo.flags));
        buffer.append("}");
    }

    public static void packMediaInfoArray(Buffer buffer, MediaInfo[] mediaInfoArray) {
        if (mediaInfoArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.mediarecorder.MediaInfo.class.getName());
        buffer.append("[]");
        for (int i = 0; i < mediaInfoArray.length; ++i) {
            buffer.append(":");
            Transport_mediarecorder.packMediaInfo(buffer, mediaInfoArray[i]);
        }
        buffer.append("}");
    }

    public static void packRecordingLength(Buffer buffer, RecordingLength recordingLength) {
        if (recordingLength == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.mediarecorder.RecordingLength.class.getName());
        buffer.append(":");
        buffer.append(Long.toString(recordingLength.secondsElapsed));
        buffer.append(":");
        buffer.append(Long.toString(recordingLength.secondsRemaining));
        buffer.append("}");
    }

    public static void packRecordingLengthArray(Buffer buffer, RecordingLength[] recordingLengthArray) {
        if (recordingLengthArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.mediarecorder.RecordingLength.class.getName());
        buffer.append("[]");
        for (int i = 0; i < recordingLengthArray.length; ++i) {
            buffer.append(":");
            Transport_mediarecorder.packRecordingLength(buffer, recordingLengthArray[i]);
        }
        buffer.append("}");
    }

}

