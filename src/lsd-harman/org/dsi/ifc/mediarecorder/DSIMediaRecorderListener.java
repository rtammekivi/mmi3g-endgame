/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.mediarecorder;

import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.mediarecorder.DatabaseSpace;
import org.dsi.ifc.mediarecorder.DeletionStatus;
import org.dsi.ifc.mediarecorder.DeviceInfo;
import org.dsi.ifc.mediarecorder.FormatStatus;
import org.dsi.ifc.mediarecorder.ImportStatus;
import org.dsi.ifc.mediarecorder.ListEntry;
import org.dsi.ifc.mediarecorder.MediaInfo;
import org.dsi.ifc.mediarecorder.RecordingLength;

public interface DSIMediaRecorderListener
extends DSIListener {
    public void updateSyncedFilesSinceActivation(long var1, int var3);

    public void updateBrowseMode(int var1, int var2);

    public void updateDeviceList(DeviceInfo[] var1, int var2);

    public void updateMediaList(MediaInfo[] var1, int var2);

    public void updateContentFilter(boolean var1, int var2);

    public void updateActiveMedia(long var1, long var3, int var5);

    public void updateBrowseFolder(ListEntry[] var1, int var2);

    public void updateListSize(long var1, int var3);

    public void updateImportProgress(long var1, int var3);

    public void updateDeletionProgress(long var1, int var3);

    public void updateFormatProgress(long var1, int var3);

    public void updateDatabaseSpace(DatabaseSpace var1, int var2);

    public void updateImplicitCallName(String var1, int var2);

    public void updateImplicitVMName(String var1, int var2);

    public void updateRecordingLength(RecordingLength var1, int var2);

    public void updateImportStatus(ImportStatus var1, int var2);

    public void updateDeletionStatus(DeletionStatus var1, int var2);

    public void updateFormatStatus(FormatStatus var1, int var2);

    public void responseList(ListEntry[] var1, int var2);

    public void selectionResult(int var1, long var2, boolean var4);
}

