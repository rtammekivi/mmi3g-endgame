/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.sdarstuner.CategoryInfo
 *  org.dsi.ifc.sdarstuner.RadioText
 *  org.dsi.ifc.sdarstuner.ServiceStatus
 *  org.dsi.ifc.sdarstuner.ServiceStatus2
 *  org.dsi.ifc.sdarstuner.ServiceStatus3
 *  org.dsi.ifc.sdarstuner.SignalQuality
 *  org.dsi.ifc.sdarstuner.StationInfo
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.TransportUtils;
import org.dsi.ifc.sdarstuner.CategoryInfo;
import org.dsi.ifc.sdarstuner.RadioText;
import org.dsi.ifc.sdarstuner.ServiceStatus;
import org.dsi.ifc.sdarstuner.ServiceStatus2;
import org.dsi.ifc.sdarstuner.ServiceStatus3;
import org.dsi.ifc.sdarstuner.SignalQuality;
import org.dsi.ifc.sdarstuner.StationInfo;

public final class Transport_sdarstuner
extends TransportUtils {

    public static void packCategoryInfo(Buffer buffer, CategoryInfo categoryInfo) {
        if (categoryInfo == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.sdarstuner.CategoryInfo.class.getName());
        buffer.append(":");
        buffer.append(Short.toString(categoryInfo.CategoryNumber));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(categoryInfo.ShortLabel));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(categoryInfo.FullLabel));
        buffer.append("}");
    }

    public static void packCategoryInfoArray(Buffer buffer, CategoryInfo[] categoryInfoArray) {
        if (categoryInfoArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.sdarstuner.CategoryInfo.class.getName());
        buffer.append("[]");
        for (int i = 0; i < categoryInfoArray.length; ++i) {
            buffer.append(":");
            Transport_sdarstuner.packCategoryInfo(buffer, categoryInfoArray[i]);
        }
        buffer.append("}");
    }

    public static void packRadioText(Buffer buffer, RadioText radioText) {
        if (radioText == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.sdarstuner.RadioText.class.getName());
        buffer.append(":");
        buffer.append(Short.toString(radioText.StationNumber));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(radioText.ShortArtistName));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(radioText.LongArtistName));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(radioText.ArtistID));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(radioText.ShortProgramTitle));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(radioText.LongProgramTitle));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(radioText.ProgramID));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(radioText.Composer));
        buffer.append("}");
    }

    public static void packRadioTextArray(Buffer buffer, RadioText[] radioTextArray) {
        if (radioTextArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.sdarstuner.RadioText.class.getName());
        buffer.append("[]");
        for (int i = 0; i < radioTextArray.length; ++i) {
            buffer.append(":");
            Transport_sdarstuner.packRadioText(buffer, radioTextArray[i]);
        }
        buffer.append("}");
    }

    public static void packServiceStatus(Buffer buffer, ServiceStatus serviceStatus) {
        if (serviceStatus == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.sdarstuner.ServiceStatus.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(serviceStatus.AudioStatus));
        buffer.append(":");
        buffer.append(Integer.toString(serviceStatus.SignalStatus));
        buffer.append(":");
        buffer.append(Integer.toString(serviceStatus.ListUpdateStatus));
        buffer.append(":");
        buffer.append(Short.toString(serviceStatus.ListUpdatePercentage));
        buffer.append(":");
        buffer.append(Integer.toString(serviceStatus.Subsription));
        buffer.append("}");
    }

    public static void packServiceStatusArray(Buffer buffer, ServiceStatus[] serviceStatusArray) {
        if (serviceStatusArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.sdarstuner.ServiceStatus.class.getName());
        buffer.append("[]");
        for (int i = 0; i < serviceStatusArray.length; ++i) {
            buffer.append(":");
            Transport_sdarstuner.packServiceStatus(buffer, serviceStatusArray[i]);
        }
        buffer.append("}");
    }

    public static void packServiceStatus2(Buffer buffer, ServiceStatus2 serviceStatus2) {
        if (serviceStatus2 == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.sdarstuner.ServiceStatus2.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(serviceStatus2.AudioStatus));
        buffer.append(":");
        buffer.append(Integer.toString(serviceStatus2.AntennaStatus));
        buffer.append(":");
        buffer.append(Integer.toString(serviceStatus2.ListUpdateStatus));
        buffer.append(":");
        buffer.append(Short.toString(serviceStatus2.ListUpdatePercentage));
        buffer.append(":");
        buffer.append(Integer.toString(serviceStatus2.Subsription));
        buffer.append(":");
        buffer.append(Integer.toString(serviceStatus2.DataUpdateStatus));
        buffer.append(":");
        buffer.append(Integer.toString(serviceStatus2.DataSubsription));
        buffer.append("}");
    }

    public static void packServiceStatus2Array(Buffer buffer, ServiceStatus2[] serviceStatus2Array) {
        if (serviceStatus2Array == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.sdarstuner.ServiceStatus2.class.getName());
        buffer.append("[]");
        for (int i = 0; i < serviceStatus2Array.length; ++i) {
            buffer.append(":");
            Transport_sdarstuner.packServiceStatus2(buffer, serviceStatus2Array[i]);
        }
        buffer.append("}");
    }

    public static void packServiceStatus3(Buffer buffer, ServiceStatus3 serviceStatus3) {
        if (serviceStatus3 == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.sdarstuner.ServiceStatus3.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(serviceStatus3.AudioStatus));
        buffer.append(":");
        buffer.append(Integer.toString(serviceStatus3.AntennaStatus));
        buffer.append(":");
        buffer.append(Integer.toString(serviceStatus3.ListUpdateStatus));
        buffer.append(":");
        buffer.append(Short.toString(serviceStatus3.ListUpdatePercentage));
        buffer.append(":");
        buffer.append(Integer.toString(serviceStatus3.Subsription));
        buffer.append(":");
        buffer.append(Integer.toString(serviceStatus3.DataUpdateStatus));
        buffer.append(":");
        buffer.append(Integer.toString(serviceStatus3.DataSubsription));
        buffer.append(":");
        buffer.append(Integer.toString(serviceStatus3.SubscriptionUpdateStatus));
        buffer.append("}");
    }

    public static void packServiceStatus3Array(Buffer buffer, ServiceStatus3[] serviceStatus3Array) {
        if (serviceStatus3Array == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.sdarstuner.ServiceStatus3.class.getName());
        buffer.append("[]");
        for (int i = 0; i < serviceStatus3Array.length; ++i) {
            buffer.append(":");
            Transport_sdarstuner.packServiceStatus3(buffer, serviceStatus3Array[i]);
        }
        buffer.append("}");
    }

    public static void packSignalQuality(Buffer buffer, SignalQuality signalQuality) {
        if (signalQuality == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.sdarstuner.SignalQuality.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(signalQuality.CompositeQuality));
        buffer.append(":");
        buffer.append(Integer.toString(signalQuality.SatelliteQuality));
        buffer.append(":");
        buffer.append(Integer.toString(signalQuality.TerrestrialQuality));
        buffer.append("}");
    }

    public static void packSignalQualityArray(Buffer buffer, SignalQuality[] signalQualityArray) {
        if (signalQualityArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.sdarstuner.SignalQuality.class.getName());
        buffer.append("[]");
        for (int i = 0; i < signalQualityArray.length; ++i) {
            buffer.append(":");
            Transport_sdarstuner.packSignalQuality(buffer, signalQualityArray[i]);
        }
        buffer.append("}");
    }

    public static void packStationInfo(Buffer buffer, StationInfo stationInfo) {
        if (stationInfo == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.sdarstuner.StationInfo.class.getName());
        buffer.append(":");
        buffer.append(Short.toString(stationInfo.StationNumber));
        buffer.append(":");
        buffer.append(Short.toString(stationInfo.SID));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(stationInfo.ShortLabel));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(stationInfo.FullLabel));
        buffer.append(":");
        buffer.append(Integer.toString(stationInfo.Subsription));
        buffer.append(":");
        buffer.append(Short.toString(stationInfo.CategoryNumber));
        buffer.append("}");
    }

    public static void packStationInfoArray(Buffer buffer, StationInfo[] stationInfoArray) {
        if (stationInfoArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.sdarstuner.StationInfo.class.getName());
        buffer.append("[]");
        for (int i = 0; i < stationInfoArray.length; ++i) {
            buffer.append(":");
            Transport_sdarstuner.packStationInfo(buffer, stationInfoArray[i]);
        }
        buffer.append("}");
    }

}

