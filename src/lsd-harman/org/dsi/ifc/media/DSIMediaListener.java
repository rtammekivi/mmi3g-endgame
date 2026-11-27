/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.media;

import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.media.AudioStream;
import org.dsi.ifc.media.Capabilities;
import org.dsi.ifc.media.DeviceInfo;
import org.dsi.ifc.media.EntryInfo;
import org.dsi.ifc.media.ListEntry;
import org.dsi.ifc.media.MediaInfo;
import org.dsi.ifc.media.PlaybackMode;

public interface DSIMediaListener
extends DSIListener {
    public void updateSyncedFilesSinceActivation(long var1, int var3);

    public void updateParentalML(long var1, int var3);

    public void updateVideoFormat(long var1, int var3);

    public void updateVideoNorm(int var1, int var2);

    public void updateCmdBlockingMask(int var1, int var2);

    public void updatePreferredLanguage(String var1, int var2);

    public void updateNumVideoAngles(long var1, int var3);

    public void updatePlaybackModeList(PlaybackMode[] var1, int var2);

    public void updatePlaybackMode(int var1, int var2);

    public void updateBrowseMode(int var1, int var2);

    public void updateContentFilter(boolean var1, int var2);

    public void updateLoaderState(int var1, int var2);

    public void updatePlaybackState(int var1, int var2);

    public void updateActiveMedia(long var1, long var3, int var5);

    public void updatePlaybackFolder(ListEntry[] var1, int var2);

    public void updateBrowseFolder(ListEntry[] var1, int var2);

    public void updateMediaList(MediaInfo[] var1, int var2);

    public void updateCapabilities(Capabilities var1, int var2);

    public void updateDeviceList(DeviceInfo[] var1, int var2);

    public void updatePlayPosition(long var1, int var3, int var4);

    public void updateListSize(long var1, int var3);

    public void updateActiveVideoAngle(long var1, int var3);

    public void updateAudioStreamList(AudioStream[] var1, int var2);

    public void updateActiveAudioStream(long var1, int var3);

    public void updateSubtitleList(long[] var1, int var2);

    public void updateActiveSubtitle(long var1, int var3);

    public void responseCmdBlocked(int var1);

    public void responseRating(long var1, long var3);

    public void responseFullyQualifiedName(long var1, String var3);

    public void responseTempPMLRequest(long var1);

    public void responseList(ListEntry[] var1, int var2);

    public void responseDetailInfo(EntryInfo var1);

    public void responseResetFactorySettings(int var1, boolean var2);

    public void responseDvdEvent(int var1);
}

