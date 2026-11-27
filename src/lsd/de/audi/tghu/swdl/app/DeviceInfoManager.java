/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.swdl.app;

public interface DeviceInfoManager {
    public boolean isAccessSelection();

    public boolean isSummarySelection();

    public boolean isPreCondition();

    public boolean isPostCondition();

    public void setReplaceUpToDateDevices(boolean var1);

    public void setIgnoreOldVersion(boolean var1);

    public void doGetDevices(int var1, String var2, boolean var3);

    public void updateDeviceList(String[] var1, int[] var2);

    public void doSelectDevice(int var1);

    public void updateInfoFilePath(String var1, String var2);

    public void doGetLanguages();

    public void displayLanguageInfo(String var1);

    public void updateLanguageList(String[] var1, short var2, short var3);

    public void doSelectLanguage(int var1);

    public void updateSelectedLanguage(short var1);

    public void updateModuleList(String[] var1, int[] var2, short[] var3);

    public void doSelectModule(int var1);

    public void setIsNoExclusiveBoloUpdate(boolean var1);

    public void setIsDataModule(boolean var1);

    public void updateFileList(String[] var1);

    public void setTargetVersions(long[] var1);

    public void setVersions(long[] var1);

    public void doSelectFile(int var1);

    public void updateFileDetails(String var1);

    public void setAdditionalInfo(int[] var1);

    public void updateErrors(String var1);

    public void updateSummary(String var1);

    public void leaveSummaryChanged();
}

