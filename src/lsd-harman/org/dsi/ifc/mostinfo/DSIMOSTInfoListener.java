/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.mostinfo;

import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.mostinfo.DeviceInfoData;

public interface DSIMOSTInfoListener
extends DSIListener {
    public void updateMostNodeCount(short var1, int var2);

    public void updateMostCommunicationState(int var1, int var2);

    public void updateDeviceInfoData(DeviceInfoData var1, int var2);

    public void deviceInfo(int var1, int var2, short var3, int var4, short[] var5);

    public void fBlockList(int var1, int var2, int[] var3);

    public void groupAddress(int var1, short var2, int var3, int var4);
}

