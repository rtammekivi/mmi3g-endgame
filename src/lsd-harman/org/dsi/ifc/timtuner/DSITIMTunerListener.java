/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.timtuner;

import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.timtuner.TIMMemoUsage;
import org.dsi.ifc.timtuner.TIMMessage;
import org.dsi.ifc.timtuner.TIMRecordingSettings;
import org.dsi.ifc.timtuner.TIMStatus;
import org.dsi.ifc.timtuner.TIMTimer;

public interface DSITIMTunerListener
extends DSIListener {
    public void updateTIMMessageList(TIMMessage[] var1, int var2);

    public void updateTIMTimerList(TIMTimer[] var1, int var2);

    public void updateTIMStatus(TIMStatus var1, int var2);

    public void updateTIMMemoUsage(TIMMemoUsage var1, int var2);

    public void updateTIMAvailable(int var1, int var2);

    public void updateTIMRecordingSettings(TIMRecordingSettings var1, int var2);

    public void playback(int var1);
}

