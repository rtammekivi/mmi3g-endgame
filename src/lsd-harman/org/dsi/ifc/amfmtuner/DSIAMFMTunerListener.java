/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.amfmtuner;

import org.dsi.ifc.amfmtuner.AdditionalStationInfo;
import org.dsi.ifc.amfmtuner.HDPSDInfo;
import org.dsi.ifc.amfmtuner.RadioText;
import org.dsi.ifc.amfmtuner.Station;
import org.dsi.ifc.amfmtuner.WavebandInfo;
import org.dsi.ifc.base.DSIListener;

public interface DSIAMFMTunerListener
extends DSIListener {
    public void updateSelectedStation(Station var1, int var2);

    public void updateStationList(Station[] var1, int var2);

    public void updateStationListMW(int[] var1, int var2);

    public void updateStationListLW(int[] var1, int var2);

    public void updateWavebandInfoList(WavebandInfo[] var1, int var2);

    public void updateRadioText(RadioText var1, int var2);

    public void updateAFSwitchStatus(boolean var1, int var2);

    public void updateREGSwitchStatus(int var1, int var2);

    public void updateLinkingUsageStatus(int var1, int var2);

    public void updateDetectedDevice(int var1, int var2);

    public void updateAdditionalStationInfo(AdditionalStationInfo var1, int var2);

    public void updateHDMode(int var1, int var2);

    public void updateHDPSDInfo(HDPSDInfo var1, int var2);

    public void tuneWavebandStatus(int var1);

    public void tuneFrequencyStepsStatus(int var1);

    public void selectStationStatus(int var1);

    public void seekStationStatus(int var1);

    public void autostoreStatus(int var1);
}

