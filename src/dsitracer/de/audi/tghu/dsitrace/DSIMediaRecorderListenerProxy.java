/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.base.DSIListener
 *  org.dsi.ifc.mediarecorder.DSIMediaRecorderListener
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

import de.audi.tghu.dsitrace.AbstractListenerTraceProxy;
import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.ITraceRegistry;
import de.audi.tghu.dsitrace.TransportUtils;
import de.audi.tghu.dsitrace.Transport_mediarecorder;
import java.util.Dictionary;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.mediarecorder.DSIMediaRecorderListener;
import org.dsi.ifc.mediarecorder.DatabaseSpace;
import org.dsi.ifc.mediarecorder.DeletionStatus;
import org.dsi.ifc.mediarecorder.DeviceInfo;
import org.dsi.ifc.mediarecorder.FormatStatus;
import org.dsi.ifc.mediarecorder.ImportStatus;
import org.dsi.ifc.mediarecorder.ListEntry;
import org.dsi.ifc.mediarecorder.MediaInfo;
import org.dsi.ifc.mediarecorder.RecordingLength;

public final class DSIMediaRecorderListenerProxy
extends AbstractListenerTraceProxy
implements DSIMediaRecorderListener {

    public DSIMediaRecorderListenerProxy(ITraceRegistry iTraceRegistry, int n, Object object, Dictionary dictionary) {
        super(iTraceRegistry, n, object, dictionary);
        this.yySetTypeName(org.dsi.ifc.mediarecorder.DSIMediaRecorderListener.class.getName());
    }

    public DSIMediaRecorderListenerProxy(ITraceRegistry iTraceRegistry, DSIListener dSIListener, int n) {
        super(iTraceRegistry, dSIListener, n);
        this.yySetTypeName(org.dsi.ifc.mediarecorder.DSIMediaRecorderListener.class.getName());
    }

    public void updateSyncedFilesSinceActivation(long l, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateSyncedFilesSinceActivation");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMediaRecorderListener)this.yyDestService).updateSyncedFilesSinceActivation(l, n);
    }

    public void updateBrowseMode(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateBrowseMode");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMediaRecorderListener)this.yyDestService).updateBrowseMode(n, n2);
    }

    public void updateDeviceList(DeviceInfo[] deviceInfoArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateDeviceList");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_mediarecorder.packDeviceInfoArray(buffer, deviceInfoArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMediaRecorderListener)this.yyDestService).updateDeviceList(deviceInfoArray, n);
    }

    public void updateMediaList(MediaInfo[] mediaInfoArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateMediaList");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_mediarecorder.packMediaInfoArray(buffer, mediaInfoArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMediaRecorderListener)this.yyDestService).updateMediaList(mediaInfoArray, n);
    }

    public void updateContentFilter(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateContentFilter");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMediaRecorderListener)this.yyDestService).updateContentFilter(bl, n);
    }

    public void updateActiveMedia(long l, long l2, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateActiveMedia");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l2);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMediaRecorderListener)this.yyDestService).updateActiveMedia(l, l2, n);
    }

    public void updateBrowseFolder(ListEntry[] listEntryArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateBrowseFolder");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_mediarecorder.packListEntryArray(buffer, listEntryArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMediaRecorderListener)this.yyDestService).updateBrowseFolder(listEntryArray, n);
    }

    public void updateListSize(long l, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateListSize");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMediaRecorderListener)this.yyDestService).updateListSize(l, n);
    }

    public void updateImportProgress(long l, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateImportProgress");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMediaRecorderListener)this.yyDestService).updateImportProgress(l, n);
    }

    public void updateDeletionProgress(long l, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateDeletionProgress");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMediaRecorderListener)this.yyDestService).updateDeletionProgress(l, n);
    }

    public void updateFormatProgress(long l, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateFormatProgress");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMediaRecorderListener)this.yyDestService).updateFormatProgress(l, n);
    }

    public void updateDatabaseSpace(DatabaseSpace databaseSpace, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateDatabaseSpace");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_mediarecorder.packDatabaseSpace(buffer, databaseSpace);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMediaRecorderListener)this.yyDestService).updateDatabaseSpace(databaseSpace, n);
    }

    public void updateImplicitCallName(String string, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateImplicitCallName");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packString(buffer, string);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMediaRecorderListener)this.yyDestService).updateImplicitCallName(string, n);
    }

    public void updateImplicitVMName(String string, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateImplicitVMName");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packString(buffer, string);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMediaRecorderListener)this.yyDestService).updateImplicitVMName(string, n);
    }

    public void updateRecordingLength(RecordingLength recordingLength, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateRecordingLength");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_mediarecorder.packRecordingLength(buffer, recordingLength);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMediaRecorderListener)this.yyDestService).updateRecordingLength(recordingLength, n);
    }

    public void updateImportStatus(ImportStatus importStatus, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateImportStatus");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_mediarecorder.packImportStatus(buffer, importStatus);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMediaRecorderListener)this.yyDestService).updateImportStatus(importStatus, n);
    }

    public void updateDeletionStatus(DeletionStatus deletionStatus, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateDeletionStatus");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_mediarecorder.packDeletionStatus(buffer, deletionStatus);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMediaRecorderListener)this.yyDestService).updateDeletionStatus(deletionStatus, n);
    }

    public void updateFormatStatus(FormatStatus formatStatus, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateFormatStatus");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_mediarecorder.packFormatStatus(buffer, formatStatus);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMediaRecorderListener)this.yyDestService).updateFormatStatus(formatStatus, n);
    }

    public void responseList(ListEntry[] listEntryArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "responseList");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_mediarecorder.packListEntryArray(buffer, listEntryArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMediaRecorderListener)this.yyDestService).responseList(listEntryArray, n);
    }

    public void selectionResult(int n, long l, boolean bl) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "selectionResult");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMediaRecorderListener)this.yyDestService).selectionResult(n, l, bl);
    }

}

