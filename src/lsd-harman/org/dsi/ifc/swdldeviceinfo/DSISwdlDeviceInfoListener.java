/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.swdldeviceinfo;

import org.dsi.ifc.base.DSIListener;

public interface DSISwdlDeviceInfoListener
extends DSIListener {
    public void updateSummaryChanged(String var1, int var2);

    public void getDevices(String[] var1, int[] var2);

    public void getModules(String[] var1, int[] var2, short[] var3);

    public void getLanguages(String[] var1, short var2, short var3);

    public void getErrors(int[] var1, short[] var2);

    public void isDataModule(boolean var1);

    public void isNoExclusiveBoloUpdate(boolean var1);

    public void getVersions(long[] var1);

    public void getTargetVersions(long[] var1);

    public void getAdditionalInfo(int[] var1);

    public void getFileNames(String[] var1);

    public void getFileDetails(int var1, long var2, long var4, long var6, boolean var8, boolean var9, String var10, String var11);

    public void getInfoFilePath(String var1, String var2);
}

