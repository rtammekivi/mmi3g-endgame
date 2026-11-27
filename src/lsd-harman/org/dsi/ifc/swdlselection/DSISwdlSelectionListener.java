/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.swdlselection;

import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.swdlselection.ConfigInfo;
import org.dsi.ifc.swdlselection.LameClient;

public interface DSISwdlSelectionListener
extends DSIListener {
    public void updateLameClients(LameClient[] var1, int var2);

    public void updateSoftwareEnabling(int[] var1, int var2);

    public void updateIllegalFSCs(int[] var1, int var2);

    public void updateAreFSCsSigned(boolean var1, int var2);

    public void updateLimitedLifetime(boolean var1, int var2);

    public void updateEngineering(boolean var1, int var2);

    public void updateUserSwdl(boolean var1, int var2);

    public void updateRingNotOK(boolean var1, int var2);

    public void updateEndDownload(boolean var1, int var2);

    public void updateConfigCheck(ConfigInfo var1, int var2);

    public void updateConfigPrepare(String var1, int var2);

    public void updateConfigFinalize(ConfigInfo var1, int var2);

    public void updateInsertedSDCards(byte var1, int var2);

    public void getMedia(int[] var1);

    public void storeNfsIpAddress(String var1);

    public void setMedium(int var1, String var2, String[] var3);

    public void setRelease(int var1, String var2);

    public void getUserDefinedAllowed(boolean var1);

    public void setTargetLanguage(short var1);

    public void getIncompatibleDevices(String[] var1, String[] var2);

    public void checkConsistency(int var1);

    public void startVersionUpload(boolean var1);

    public void encryptFile(String var1, int var2);

    public void checkSignature(boolean var1, String var2);

    public void getPublicKey(short[] var1, boolean var2);

    public void checkSingleFsc(int var1, int var2);

    public void decryptFile(String var1, int var2);

    public void checkConsistencyEx(int var1, boolean var2, String var3, int var4);

    public void abortSetMedium();

    public void abortSetRelease();

    public void getFinalizeTargets(int[] var1);

    public void setFinalizeTarget(int var1, long var2, long var4, long var6);
}

