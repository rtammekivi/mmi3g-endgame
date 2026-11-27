/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.tvtuner;

import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.tvtuner.EPGFullInfo;
import org.dsi.ifc.tvtuner.EPGShortInfo;
import org.dsi.ifc.tvtuner.EWSInfo;
import org.dsi.ifc.tvtuner.ProgramInfo;
import org.dsi.ifc.tvtuner.ServiceInfo;

public interface DSITVTunerListener
extends DSIListener {
    public void updateTunerState(int var1, int var2);

    public void updateServiceList(ServiceInfo[] var1, int var2);

    public void updateSelectedService(ProgramInfo var1, int var2);

    public void updateSelectedSource(int var1, int var2);

    public void updateTVNormArea(int var1, int var2);

    public void updateAudioFormat(int var1, int var2);

    public void updateVideoFormat(int var1, int var2);

    public void updateMuteState(int var1, int var2);

    public void updateTerminalMode(int var1, int var2);

    public void updateScreenModeTT(int var1, int var2);

    public void updateKeyPanelState(int var1, int var2);

    public void updateDiversityState(int var1, int var2);

    public void updateTVNormList(int[] var1, int var2);

    public void updateTVNormAreaSubList(int[] var1, int var2);

    public void updateAV1Norm(int var1, int var2);

    public void updateAV2Norm(int var1, int var2);

    public void updateEPGMode(int var1, int var2);

    public void updateEPGListData(EPGShortInfo[] var1, int var2);

    public void updateEPGDetailData(EPGFullInfo var1, int var2);

    public void updateEPGProgress(byte var1, int var2);

    public void updatePresetKeyPanel(int var1, int var2);

    public void updateTypeDescr(String var1, int var2);

    public void updateFBlockKey(int var1, int var2);

    public void updateEWSInfoList(EWSInfo[] var1, int var2);

    public void updateAutostoreRunning(boolean var1, int var2);

    public void updateAutostoreProgress(byte var1, int var2);

    public void selectService(int var1);

    public void selectNextService(int var1);

    public void switchSource(int var1);

    public void getEPGDetailData(int var1);

    public void startAutostore(int var1);

    public void stopAutostore(int var1);
}

