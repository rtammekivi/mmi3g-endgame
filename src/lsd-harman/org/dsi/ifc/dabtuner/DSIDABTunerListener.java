/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.dabtuner;

import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.dabtuner.AudioStatus;
import org.dsi.ifc.dabtuner.ComponentInfo;
import org.dsi.ifc.dabtuner.DataServiceInfo;
import org.dsi.ifc.dabtuner.EnsembleInfo;
import org.dsi.ifc.dabtuner.FrequencyInfo;
import org.dsi.ifc.dabtuner.RadioText;
import org.dsi.ifc.dabtuner.ServiceInfo;

public interface DSIDABTunerListener
extends DSIListener {
    public void updateSelectedEnsemble(EnsembleInfo var1, int var2);

    public void updateSelectedService(ServiceInfo var1, int var2);

    public void updateSelectedComponent(ComponentInfo var1, int var2);

    public void updateSelectedFrequency(FrequencyInfo var1, int var2);

    public void updateEnsembleList(EnsembleInfo[] var1, int var2);

    public void updateServiceList(ServiceInfo[] var1, int var2);

    public void updateComponentList(ComponentInfo[] var1, int var2);

    public void updateDataServiceList(DataServiceInfo[] var1, int var2);

    public void updateFrequencyList(FrequencyInfo[] var1, int var2);

    public void updateRadioText(RadioText var1, int var2);

    public void updateSyncStatus(int var1, int var2);

    public void updateQuality(short var1, int var2);

    public void updateDRCSwitchStatus(boolean var1, int var2);

    public void updateLinkingSwitchStatus(int var1, int var2);

    public void updateFrequencyTableSwitchStatus(int var1, int var2);

    public void updateAnnouncementFilterSwitchStatus(int var1, int var2);

    public void updateAnnouncementStatus(int var1, int var2);

    public void updateLinkingStatus(int var1, int var2);

    public void updateLinkingUsageStatus(int var1, int var2);

    public void updateAudioStatus(AudioStatus var1, int var2);

    public void updateDetectedDevice(int var1, int var2);

    public void updateQualityInfo(String var1, int var2);

    public void selectServiceStatus(int var1);

    public void seekServiceStatus(int var1);

    public void tuneEnsembleStatus(int var1);

    public void selectDataServiceStatus(int var1);
}

