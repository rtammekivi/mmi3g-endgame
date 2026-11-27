/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.carservice.SBrightness
 *  org.dsi.ifc.carservice.SClampSignal
 *  org.dsi.ifc.carservice.SMotorData
 *  org.dsi.ifc.carservice.SOilLevelData
 *  org.dsi.ifc.carservice.SServiceCapabilities
 *  org.dsi.ifc.carservice.SServiceInformation
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.TransportUtils;
import org.dsi.ifc.carservice.SBrightness;
import org.dsi.ifc.carservice.SClampSignal;
import org.dsi.ifc.carservice.SMotorData;
import org.dsi.ifc.carservice.SOilLevelData;
import org.dsi.ifc.carservice.SServiceCapabilities;
import org.dsi.ifc.carservice.SServiceInformation;

public final class Transport_carservice
extends TransportUtils {

    public static void packSBrightness(Buffer buffer, SBrightness sBrightness) {
        if (sBrightness == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carservice.SBrightness.class.getName());
        buffer.append(":");
        buffer.append(Short.toString(sBrightness.clamp_58S));
        buffer.append(":");
        buffer.append(Short.toString(sBrightness.clamp_58D));
        buffer.append("}");
    }

    public static void packSBrightnessArray(Buffer buffer, SBrightness[] sBrightnessArray) {
        if (sBrightnessArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carservice.SBrightness.class.getName());
        buffer.append("[]");
        for (int i = 0; i < sBrightnessArray.length; ++i) {
            buffer.append(":");
            Transport_carservice.packSBrightness(buffer, sBrightnessArray[i]);
        }
        buffer.append("}");
    }

    public static void packSClampSignal(Buffer buffer, SClampSignal sClampSignal) {
        if (sClampSignal == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carservice.SClampSignal.class.getName());
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(sClampSignal.clamp_S));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(sClampSignal.clamp_15));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(sClampSignal.clamp_x));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(sClampSignal.clamp_50));
        buffer.append("}");
    }

    public static void packSClampSignalArray(Buffer buffer, SClampSignal[] sClampSignalArray) {
        if (sClampSignalArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carservice.SClampSignal.class.getName());
        buffer.append("[]");
        for (int i = 0; i < sClampSignalArray.length; ++i) {
            buffer.append(":");
            Transport_carservice.packSClampSignal(buffer, sClampSignalArray[i]);
        }
        buffer.append("}");
    }

    public static void packSMotorData(Buffer buffer, SMotorData sMotorData) {
        if (sMotorData == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carservice.SMotorData.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(sMotorData.velocity));
        buffer.append(":");
        buffer.append(Integer.toString(sMotorData.motorRevolution));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(sMotorData.stopFlag));
        buffer.append("}");
    }

    public static void packSMotorDataArray(Buffer buffer, SMotorData[] sMotorDataArray) {
        if (sMotorDataArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carservice.SMotorData.class.getName());
        buffer.append("[]");
        for (int i = 0; i < sMotorDataArray.length; ++i) {
            buffer.append(":");
            Transport_carservice.packSMotorData(buffer, sMotorDataArray[i]);
        }
        buffer.append("}");
    }

    public static void packSOilLevelData(Buffer buffer, SOilLevelData sOilLevelData) {
        if (sOilLevelData == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carservice.SOilLevelData.class.getName());
        buffer.append(":");
        buffer.append(Short.toString(sOilLevelData.oilRefill));
        buffer.append(":");
        buffer.append(Short.toString(sOilLevelData.oilLevel));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(sOilLevelData.oilSystemActive));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(sOilLevelData.notUnderHotRunningConditions));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(sOilLevelData.congestionWarningActive));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(sOilLevelData.indicationActive));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(sOilLevelData.minWarnActive));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(sOilLevelData.sensorErrorActive));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(sOilLevelData.tiltActive));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(sOilLevelData.underFillWarninActive));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(sOilLevelData.oilLevelNotAvailable));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(sOilLevelData.oilOk));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(sOilLevelData.runningMotorActive));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(sOilLevelData.motorAltActive));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(sOilLevelData.checkOilActive));
        buffer.append("}");
    }

    public static void packSOilLevelDataArray(Buffer buffer, SOilLevelData[] sOilLevelDataArray) {
        if (sOilLevelDataArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carservice.SOilLevelData.class.getName());
        buffer.append("[]");
        for (int i = 0; i < sOilLevelDataArray.length; ++i) {
            buffer.append(":");
            Transport_carservice.packSOilLevelData(buffer, sOilLevelDataArray[i]);
        }
        buffer.append("}");
    }

    public static void packSServiceCapabilities(Buffer buffer, SServiceCapabilities sServiceCapabilities) {
        if (sServiceCapabilities == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carservice.SServiceCapabilities.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(sServiceCapabilities.vIN));
        buffer.append(":");
        buffer.append(Integer.toString(sServiceCapabilities.oilLevel));
        buffer.append(":");
        buffer.append(Integer.toString(sServiceCapabilities.batteryChargeState));
        buffer.append(":");
        buffer.append(Integer.toString(sServiceCapabilities.aPSAudioMute));
        buffer.append(":");
        buffer.append(Integer.toString(sServiceCapabilities.displayTurnMechnic));
        buffer.append("}");
    }

    public static void packSServiceCapabilitiesArray(Buffer buffer, SServiceCapabilities[] sServiceCapabilitiesArray) {
        if (sServiceCapabilitiesArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carservice.SServiceCapabilities.class.getName());
        buffer.append("[]");
        for (int i = 0; i < sServiceCapabilitiesArray.length; ++i) {
            buffer.append(":");
            Transport_carservice.packSServiceCapabilities(buffer, sServiceCapabilitiesArray[i]);
        }
        buffer.append("}");
    }

    public static void packSServiceInformation(Buffer buffer, SServiceInformation sServiceInformation) {
        if (sServiceInformation == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carservice.SServiceInformation.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(sServiceInformation.statusServiceDistance));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(sServiceInformation.distanceUnit));
        buffer.append(":");
        buffer.append(Integer.toString(sServiceInformation.serviceDistance));
        buffer.append(":");
        buffer.append(Integer.toString(sServiceInformation.statusServiceTime));
        buffer.append(":");
        buffer.append(Integer.toString(sServiceInformation.serviceTime));
        buffer.append("}");
    }

    public static void packSServiceInformationArray(Buffer buffer, SServiceInformation[] sServiceInformationArray) {
        if (sServiceInformationArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carservice.SServiceInformation.class.getName());
        buffer.append("[]");
        for (int i = 0; i < sServiceInformationArray.length; ++i) {
            buffer.append(":");
            Transport_carservice.packSServiceInformation(buffer, sServiceInformationArray[i]);
        }
        buffer.append("}");
    }

}

