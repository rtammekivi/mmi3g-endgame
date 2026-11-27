/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carclimate;

import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.carclimate.ACAirVolume;
import org.dsi.ifc.carclimate.ACCapabilities;
import org.dsi.ifc.carclimate.ACConfiguration;
import org.dsi.ifc.carclimate.ACPopupRequest;
import org.dsi.ifc.carclimate.ACSetupInfo;
import org.dsi.ifc.carclimate.ACTempMetric;
import org.dsi.ifc.carclimate.AUXHeaterCapabilities;
import org.dsi.ifc.carclimate.AUXTimer;
import org.dsi.ifc.carclimate.SEATCapabilities;

public interface DSICarClimateListener
extends DSIListener {
    public void updateACConfiguration(ACConfiguration var1, int var2);

    public void updateACCapabilities(ACCapabilities var1, int var2);

    public void updateACTempFrontLeft(int var1, int var2);

    public void updateACTempFrontRight(int var1, int var2);

    public void updateACTempRearLeft(int var1, int var2);

    public void updateACTempRearRight(int var1, int var2);

    public void updateACTempMetrics(ACTempMetric var1, int var2);

    public void updateACAirDistributionFrontLeft(int var1, int var2);

    public void updateACAirDistributionFrontRight(int var1, int var2);

    public void updateACAirDistributionRearLeft(int var1, int var2);

    public void updateACAirDistributionRearRight(int var1, int var2);

    public void updateACAirVolumeFrontLeft(ACAirVolume var1, int var2);

    public void updateACAirVolumeFrontRight(ACAirVolume var1, int var2);

    public void updateACAirVolumeRearLeft(ACAirVolume var1, int var2);

    public void updateACAirVolumeRearRight(ACAirVolume var1, int var2);

    public void updateACEcon(boolean var1, int var2);

    public void updateACAircirculation(boolean var1, int var2);

    public void updateACMiddleExhaustion(int var1, int var2);

    public void updateACIndirectAirVentilation(boolean var1, int var2);

    public void updateACSolar(boolean var1, int var2);

    public void updateACSyncMode(int var1, int var2);

    public void updateACSetupInfo(ACSetupInfo var1, int var2);

    public void updateAUXHeaterCapabilities(AUXHeaterCapabilities var1, int var2);

    public void updateAUXAuxHeater(boolean var1, int var2);

    public void updateAUXVentilation(boolean var1, int var2);

    public void updateAUXEnginePreHeater(boolean var1, int var2);

    public void updateAUXHeater(int var1, int var2);

    public void updateAUXQuickheater(int var1, int var2);

    public void updateAUXOperationTime(int var1, int var2);

    public void updateAUXTimerStatus(int var1, int var2);

    public void updateSEATCapabilities(SEATCapabilities var1, int var2);

    public void updateSEATHeaterFrontLeft(int var1, int var2);

    public void updateSEATHeaterFrontRight(int var1, int var2);

    public void updateSEATHeaterRearLeft(int var1, int var2);

    public void updateSEATHeaterRearRight(int var1, int var2);

    public void updateSEATVentilationFrontLeft(int var1, int var2);

    public void updateSEATVentilationFrontRight(int var1, int var2);

    public void updateSEATVentilationRearLeft(int var1, int var2);

    public void updateSEATVentilationRearRight(int var1, int var2);

    public void updateAUXTimer1(AUXTimer var1, int var2);

    public void updateAUXTimer2(AUXTimer var1, int var2);

    public void updateAUXTimer3(AUXTimer var1, int var2);

    public void updateACRequestPopupMode(ACPopupRequest var1, int var2);

    public void updateACStgONOffState(boolean var1, int var2);

    public void updateACTempMetricsRear(ACTempMetric var1, int var2);

    public void responseAUXTimer(int var1, AUXTimer var2);

    public void requestPopup(int var1, int var2, int var3, int var4);

    public void cancelPopup(int var1, int var2, int var3, int var4);
}

