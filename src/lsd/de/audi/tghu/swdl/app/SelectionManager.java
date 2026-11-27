/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.swdl.app;

import de.audi.tghu.swdl.app.SwdlSelectionDSIHandler;

public interface SelectionManager {
    public SwdlSelectionDSIHandler getSelectionDSIHandler();

    public void updateRingNotOk(boolean var1);

    public void updateUserSwdl(boolean var1);

    public void updateNfsIpAddress(String var1);

    public void doGetSourceMedia();

    public void updateSourceMediaList(int[] var1);

    public void doSelectSourceMediumId(int var1);

    public void doSelectSourceMediumIndex(int var1);

    public void preSelectSourceMedium(int var1);

    public void doGetDestinationMedia();

    public void updateDestinationMediaList(int[] var1);

    public void doSelectDestinationMediumId(int var1);

    public void doSelectDestinationMediumIndex(int var1);

    public void preSelectDestinationMedium(int var1);

    public void updateDestinationMedium(int var1, long var2, long var4, long var6);

    public void leaveReadingReleases();

    public void updateReleaseList(String[] var1, String var2, int var3);

    public void doSelectRelease(int var1);

    public void leaveReadingMetainfo();

    public void updateReleaseResult(String var1, int var2);

    public boolean isUserDefinedAllowed();

    public void updateUserDefinedAllowed(boolean var1);

    public void updateSelectedLanguage(short var1);

    public void doCheckStartDownload();

    public void updateConsistency(int var1);

    public void updateConsistency(int var1, boolean var2, String var3, int var4);

    public void updateIncompatibleDevices(String[] var1, String[] var2);

    public void doStartVersionUpload();

    public void versionUploadDone(boolean var1);
}

