/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carservice;

import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.carservice.SBrightness;
import org.dsi.ifc.carservice.SClampSignal;
import org.dsi.ifc.carservice.SOilLevelData;
import org.dsi.ifc.carservice.SServiceCapabilities;

public interface DSICarServiceListener
extends DSIListener {
    public void updateSwitchOffState(int var1, int var2);

    public void updateBatteryChargeState(short var1, int var2);

    public void updateVIN(short[] var1, int var2);

    public void updateOilLevelLarge(SOilLevelData var1, int var2);

    public void updateOilLevelSmall(int var1, int var2);

    public void updateOilLevelSource(boolean var1, int var2);

    public void updateClampSignal(SClampSignal var1, int var2);

    public void updateBrightness(SBrightness var1, int var2);

    public void updateFuelWarning(boolean var1, int var2);

    public void updateMotorDataStopFlag(boolean var1, int var2);

    public void updateVelocity(int var1, int var2);

    public void updateRevolution(int var1, int var2);

    public void updateAudioParkingSystemActive(boolean var1, int var2);

    public void updateServiceCapabilities(SServiceCapabilities var1, int var2);

    public void updateDisplayTurnMechStatus(int var1, int var2);

    public void updateTVVelocityThreshold(boolean var1, int var2);

    public void updateCarVelocityThreshold(boolean var1, int var2);

    public void updateExternLightActive(boolean var1, int var2);

    public void updateDisplayTurnMechDiagState(boolean var1, int var2);

    public void updateMovingIsActive(boolean var1, int var2);

    public void updateHDDVelocityThreshold(boolean var1, int var2);

    public void updateBrowserSlidesShowVelocityThreshold(boolean var1, int var2);

    public void updateBrowserBordBookShowVelocityThreshold(boolean var1, int var2);

    public void updateBrowserTravelAgentVelocityThreshold(boolean var1, int var2);

    public void updateBrowseWebVelocityThreshold(boolean var1, int var2);
}

