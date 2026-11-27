/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.profilemanager;

import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.profilemanager.ProfileInfo;

public interface DSIProfileManagerListener
extends DSIListener {
    public void updateActiveProfile(long var1, int var3);

    public void updateHomeProfile(long var1, int var3);

    public void updateProfileInfo(ProfileInfo[] var1, int var2);

    public void updateDownloadCount(long var1, int var3);

    public void updateDeviceConnected(boolean var1, int var2);

    public void updateDownloadActive(boolean var1, int var2);

    public void updateMaxLocalEntries(long var1, int var3);

    public void updateMaxPhoneEntries(long var1, int var3);

    public void updateMaxTopDestEntries(long var1, int var3);

    public void updateMaxPhoneCacheSize(long var1, int var3);

    public void newDeviceConnected(String var1);

    public void downloadToProfileResult(int var1, int var2);

    public void restartDownloadResult(int var1, int var2);

    public void downloadFinished(int var1, long var2, long var4, long var6);

    public void deviceReconnect(long var1, String var3, int var4);

    public void selectActiveProfileResult(int var1);

    public void setPINresult(int var1);

    public void savePINresult(int var1);

    public void setProfileNameResult(int var1);

    public void deleteProfilesResult(int var1);

    public void moveHomeProfileResult(int var1);

    public void entryMeterResult(long var1, long var3, long var5);
}

