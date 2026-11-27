/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.sdarstuner;

import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.sdarstuner.CategoryInfo;
import org.dsi.ifc.sdarstuner.RadioText;
import org.dsi.ifc.sdarstuner.ServiceStatus;
import org.dsi.ifc.sdarstuner.ServiceStatus2;
import org.dsi.ifc.sdarstuner.ServiceStatus3;
import org.dsi.ifc.sdarstuner.SignalQuality;
import org.dsi.ifc.sdarstuner.StationInfo;

public interface DSISDARSTunerListener
extends DSIListener {
    public void updateServiceProvider(int var1, int var2);

    public void updateElectronicSerialCode(String var1, int var2);

    public void updateElectronicSerialCodeDataModule(String var1, int var2);

    public void updateServiceStatus(ServiceStatus var1, int var2);

    public void updateServiceStatus2(ServiceStatus2 var1, int var2);

    public void updateServiceStatus3(ServiceStatus3 var1, int var2);

    public void updateSignalQuality(SignalQuality var1, int var2);

    public void updateSelectedStation(StationInfo var1, int var2);

    public void updateStationList(StationInfo[] var1, int var2);

    public void updateCategoryList(CategoryInfo[] var1, int var2);

    public void updateRadioText(RadioText var1, int var2);

    public void updateDetectedDevice(int var1, int var2);

    public void responseSelectStation(int var1);
}

