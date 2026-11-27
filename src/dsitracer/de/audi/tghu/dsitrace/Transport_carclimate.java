/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.carclimate.ACAirVolume
 *  org.dsi.ifc.carclimate.ACCapabilities
 *  org.dsi.ifc.carclimate.ACConfiguration
 *  org.dsi.ifc.carclimate.ACDistributionCapabilities
 *  org.dsi.ifc.carclimate.ACPopupRequest
 *  org.dsi.ifc.carclimate.ACSetupInfo
 *  org.dsi.ifc.carclimate.ACTempMetric
 *  org.dsi.ifc.carclimate.AUXHeaterCapabilities
 *  org.dsi.ifc.carclimate.AUXTimer
 *  org.dsi.ifc.carclimate.SEATCapabilities
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.TransportUtils;
import org.dsi.ifc.carclimate.ACAirVolume;
import org.dsi.ifc.carclimate.ACCapabilities;
import org.dsi.ifc.carclimate.ACConfiguration;
import org.dsi.ifc.carclimate.ACDistributionCapabilities;
import org.dsi.ifc.carclimate.ACPopupRequest;
import org.dsi.ifc.carclimate.ACSetupInfo;
import org.dsi.ifc.carclimate.ACTempMetric;
import org.dsi.ifc.carclimate.AUXHeaterCapabilities;
import org.dsi.ifc.carclimate.AUXTimer;
import org.dsi.ifc.carclimate.SEATCapabilities;

public final class Transport_carclimate
extends TransportUtils {

    public static void packACAirVolume(Buffer buffer, ACAirVolume aCAirVolume) {
        if (aCAirVolume == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carclimate.ACAirVolume.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(aCAirVolume.airVolume));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(aCAirVolume.airVolumeAuto));
        buffer.append(":");
        buffer.append(Integer.toString(aCAirVolume.airVolumeRegulated));
        buffer.append("}");
    }

    public static void packACAirVolumeArray(Buffer buffer, ACAirVolume[] aCAirVolumeArray) {
        if (aCAirVolumeArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carclimate.ACAirVolume.class.getName());
        buffer.append("[]");
        for (int i = 0; i < aCAirVolumeArray.length; ++i) {
            buffer.append(":");
            Transport_carclimate.packACAirVolume(buffer, aCAirVolumeArray[i]);
        }
        buffer.append("}");
    }

    public static void packACCapabilities(Buffer buffer, ACCapabilities aCCapabilities) {
        if (aCCapabilities == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carclimate.ACCapabilities.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(aCCapabilities.econ));
        buffer.append(":");
        buffer.append(Integer.toString(aCCapabilities.aircirculation));
        buffer.append(":");
        buffer.append(Integer.toString(aCCapabilities.rearhandling));
        buffer.append(":");
        buffer.append(Integer.toString(aCCapabilities.solar));
        buffer.append(":");
        buffer.append(Integer.toString(aCCapabilities.setupButton));
        buffer.append(":");
        buffer.append(Integer.toString(aCCapabilities.indirectAirVentilation));
        buffer.append(":");
        buffer.append(Integer.toString(aCCapabilities.middleExhaustion));
        buffer.append(":");
        buffer.append(Integer.toString(aCCapabilities.syncMode));
        buffer.append(":");
        Transport_carclimate.packACDistributionCapabilities(buffer, aCCapabilities.aCDistributionFront);
        buffer.append(":");
        Transport_carclimate.packACDistributionCapabilities(buffer, aCCapabilities.aCDistributionFond);
        buffer.append(":");
        buffer.append(Integer.toString(aCCapabilities.aCHeater));
        buffer.append(":");
        buffer.append(Integer.toString(aCCapabilities.aCQuickheater));
        buffer.append("}");
    }

    public static void packACCapabilitiesArray(Buffer buffer, ACCapabilities[] aCCapabilitiesArray) {
        if (aCCapabilitiesArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carclimate.ACCapabilities.class.getName());
        buffer.append("[]");
        for (int i = 0; i < aCCapabilitiesArray.length; ++i) {
            buffer.append(":");
            Transport_carclimate.packACCapabilities(buffer, aCCapabilitiesArray[i]);
        }
        buffer.append("}");
    }

    public static void packACConfiguration(Buffer buffer, ACConfiguration aCConfiguration) {
        if (aCConfiguration == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carclimate.ACConfiguration.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(aCConfiguration.vendor));
        buffer.append(":");
        buffer.append(Integer.toString(aCConfiguration.numberOfZones));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(aCConfiguration.externalDisplay));
        buffer.append("}");
    }

    public static void packACConfigurationArray(Buffer buffer, ACConfiguration[] aCConfigurationArray) {
        if (aCConfigurationArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carclimate.ACConfiguration.class.getName());
        buffer.append("[]");
        for (int i = 0; i < aCConfigurationArray.length; ++i) {
            buffer.append(":");
            Transport_carclimate.packACConfiguration(buffer, aCConfigurationArray[i]);
        }
        buffer.append("}");
    }

    public static void packACDistributionCapabilities(Buffer buffer, ACDistributionCapabilities aCDistributionCapabilities) {
        if (aCDistributionCapabilities == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carclimate.ACDistributionCapabilities.class.getName());
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(aCDistributionCapabilities.airDistribution_Auto));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(aCDistributionCapabilities.airDistribution_UP_DOWN));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(aCDistributionCapabilities.airDistribution_UP));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(aCDistributionCapabilities.airDistribution_UP_MIDDLE));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(aCDistributionCapabilities.airDistribution_MIDDLE));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(aCDistributionCapabilities.airDistribution_MIDDLE_DOWN));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(aCDistributionCapabilities.airDistribution_DOWN));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(aCDistributionCapabilities.airDistribution_All));
        buffer.append("}");
    }

    public static void packACDistributionCapabilitiesArray(Buffer buffer, ACDistributionCapabilities[] aCDistributionCapabilitiesArray) {
        if (aCDistributionCapabilitiesArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carclimate.ACDistributionCapabilities.class.getName());
        buffer.append("[]");
        for (int i = 0; i < aCDistributionCapabilitiesArray.length; ++i) {
            buffer.append(":");
            Transport_carclimate.packACDistributionCapabilities(buffer, aCDistributionCapabilitiesArray[i]);
        }
        buffer.append("}");
    }

    public static void packACPopupRequest(Buffer buffer, ACPopupRequest aCPopupRequest) {
        if (aCPopupRequest == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carclimate.ACPopupRequest.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(aCPopupRequest.zoneVl));
        buffer.append(":");
        buffer.append(Integer.toString(aCPopupRequest.zoneVR));
        buffer.append(":");
        buffer.append(Integer.toString(aCPopupRequest.zoneHL));
        buffer.append(":");
        buffer.append(Integer.toString(aCPopupRequest.zoneHR));
        buffer.append("}");
    }

    public static void packACPopupRequestArray(Buffer buffer, ACPopupRequest[] aCPopupRequestArray) {
        if (aCPopupRequestArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carclimate.ACPopupRequest.class.getName());
        buffer.append("[]");
        for (int i = 0; i < aCPopupRequestArray.length; ++i) {
            buffer.append(":");
            Transport_carclimate.packACPopupRequest(buffer, aCPopupRequestArray[i]);
        }
        buffer.append("}");
    }

    public static void packACSetupInfo(Buffer buffer, ACSetupInfo aCSetupInfo) {
        if (aCSetupInfo == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carclimate.ACSetupInfo.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(aCSetupInfo.row));
        buffer.append(":");
        buffer.append(Integer.toString(aCSetupInfo.column));
        buffer.append(":");
        buffer.append(Integer.toString(aCSetupInfo.dropDownBoxRow));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(aCSetupInfo.gUIDataValid));
        buffer.append("}");
    }

    public static void packACSetupInfoArray(Buffer buffer, ACSetupInfo[] aCSetupInfoArray) {
        if (aCSetupInfoArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carclimate.ACSetupInfo.class.getName());
        buffer.append("[]");
        for (int i = 0; i < aCSetupInfoArray.length; ++i) {
            buffer.append(":");
            Transport_carclimate.packACSetupInfo(buffer, aCSetupInfoArray[i]);
        }
        buffer.append("}");
    }

    public static void packACTempMetric(Buffer buffer, ACTempMetric aCTempMetric) {
        if (aCTempMetric == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carclimate.ACTempMetric.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(aCTempMetric.tempUnit));
        buffer.append(":");
        buffer.append(TransportUtils.encodeFloat(aCTempMetric.min));
        buffer.append(":");
        buffer.append(TransportUtils.encodeFloat(aCTempMetric.max));
        buffer.append(":");
        buffer.append(Integer.toString(aCTempMetric.steps));
        buffer.append("}");
    }

    public static void packACTempMetricArray(Buffer buffer, ACTempMetric[] aCTempMetricArray) {
        if (aCTempMetricArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carclimate.ACTempMetric.class.getName());
        buffer.append("[]");
        for (int i = 0; i < aCTempMetricArray.length; ++i) {
            buffer.append(":");
            Transport_carclimate.packACTempMetric(buffer, aCTempMetricArray[i]);
        }
        buffer.append("}");
    }

    public static void packAUXHeaterCapabilities(Buffer buffer, AUXHeaterCapabilities aUXHeaterCapabilities) {
        if (aUXHeaterCapabilities == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carclimate.AUXHeaterCapabilities.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(aUXHeaterCapabilities.auxHeater));
        buffer.append(":");
        buffer.append(Integer.toString(aUXHeaterCapabilities.auxVentilation));
        buffer.append(":");
        buffer.append(Integer.toString(aUXHeaterCapabilities.operationTime));
        buffer.append(":");
        buffer.append(Integer.toString(aUXHeaterCapabilities.timer));
        buffer.append(":");
        buffer.append(Integer.toString(aUXHeaterCapabilities.enginePreHeater));
        buffer.append(":");
        buffer.append(Integer.toString(aUXHeaterCapabilities.heater));
        buffer.append(":");
        buffer.append(Integer.toString(aUXHeaterCapabilities.quickheater));
        buffer.append("}");
    }

    public static void packAUXHeaterCapabilitiesArray(Buffer buffer, AUXHeaterCapabilities[] aUXHeaterCapabilitiesArray) {
        if (aUXHeaterCapabilitiesArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carclimate.AUXHeaterCapabilities.class.getName());
        buffer.append("[]");
        for (int i = 0; i < aUXHeaterCapabilitiesArray.length; ++i) {
            buffer.append(":");
            Transport_carclimate.packAUXHeaterCapabilities(buffer, aUXHeaterCapabilitiesArray[i]);
        }
        buffer.append("}");
    }

    public static void packAUXTimer(Buffer buffer, AUXTimer aUXTimer) {
        if (aUXTimer == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carclimate.AUXTimer.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(aUXTimer.hours));
        buffer.append(":");
        buffer.append(Integer.toString(aUXTimer.minutes));
        buffer.append(":");
        buffer.append(Integer.toString(aUXTimer.day));
        buffer.append(":");
        buffer.append(Integer.toString(aUXTimer.month));
        buffer.append(":");
        buffer.append(Integer.toString(aUXTimer.year));
        buffer.append("}");
    }

    public static void packAUXTimerArray(Buffer buffer, AUXTimer[] aUXTimerArray) {
        if (aUXTimerArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carclimate.AUXTimer.class.getName());
        buffer.append("[]");
        for (int i = 0; i < aUXTimerArray.length; ++i) {
            buffer.append(":");
            Transport_carclimate.packAUXTimer(buffer, aUXTimerArray[i]);
        }
        buffer.append("}");
    }

    public static void packSEATCapabilities(Buffer buffer, SEATCapabilities sEATCapabilities) {
        if (sEATCapabilities == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carclimate.SEATCapabilities.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(sEATCapabilities.seatheaterFront));
        buffer.append(":");
        buffer.append(Integer.toString(sEATCapabilities.seatheaterRear));
        buffer.append(":");
        buffer.append(Integer.toString(sEATCapabilities.seatVentilationFront));
        buffer.append(":");
        buffer.append(Integer.toString(sEATCapabilities.seatVentilationRear));
        buffer.append("}");
    }

    public static void packSEATCapabilitiesArray(Buffer buffer, SEATCapabilities[] sEATCapabilitiesArray) {
        if (sEATCapabilitiesArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carclimate.SEATCapabilities.class.getName());
        buffer.append("[]");
        for (int i = 0; i < sEATCapabilitiesArray.length; ++i) {
            buffer.append(":");
            Transport_carclimate.packSEATCapabilities(buffer, sEATCapabilitiesArray[i]);
        }
        buffer.append("}");
    }

}

