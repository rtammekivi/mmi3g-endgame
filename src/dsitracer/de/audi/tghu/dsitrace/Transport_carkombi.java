/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.carkombi.InspectionReset
 *  org.dsi.ifc.carkombi.SBCCapabilities
 *  org.dsi.ifc.carkombi.SBCMenueDisplayCapabilities
 *  org.dsi.ifc.carkombi.SBCWarningSpeed
 *  org.dsi.ifc.carkombi.SBordComputerDisplayData
 *  org.dsi.ifc.carkombi.SClockDate
 *  org.dsi.ifc.carkombi.SClockModus
 *  org.dsi.ifc.carkombi.SClockTime
 *  org.dsi.ifc.carkombi.SOilInspectionService
 *  org.dsi.ifc.carkombi.SResetBCParam
 *  org.dsi.ifc.carkombi.SSIACapabilities
 *  org.dsi.ifc.carkombi.SServiceInformation
 *  org.dsi.ifc.carkombi.SSettingsCapabilities
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.TransportUtils;
import org.dsi.ifc.carkombi.InspectionReset;
import org.dsi.ifc.carkombi.SBCCapabilities;
import org.dsi.ifc.carkombi.SBCMenueDisplayCapabilities;
import org.dsi.ifc.carkombi.SBCWarningSpeed;
import org.dsi.ifc.carkombi.SBordComputerDisplayData;
import org.dsi.ifc.carkombi.SClockDate;
import org.dsi.ifc.carkombi.SClockModus;
import org.dsi.ifc.carkombi.SClockTime;
import org.dsi.ifc.carkombi.SOilInspectionService;
import org.dsi.ifc.carkombi.SResetBCParam;
import org.dsi.ifc.carkombi.SSIACapabilities;
import org.dsi.ifc.carkombi.SServiceInformation;
import org.dsi.ifc.carkombi.SSettingsCapabilities;

public final class Transport_carkombi
extends TransportUtils {

    public static void packInspectionReset(Buffer buffer, InspectionReset inspectionReset) {
        if (inspectionReset == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carkombi.InspectionReset.class.getName());
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(inspectionReset.distOilReset));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(inspectionReset.timeOilReset));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(inspectionReset.inspectionDistanceReset));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(inspectionReset.inspectionTimeReset));
        buffer.append("}");
    }

    public static void packInspectionResetArray(Buffer buffer, InspectionReset[] inspectionResetArray) {
        if (inspectionResetArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carkombi.InspectionReset.class.getName());
        buffer.append("[]");
        for (int i = 0; i < inspectionResetArray.length; ++i) {
            buffer.append(":");
            Transport_carkombi.packInspectionReset(buffer, inspectionResetArray[i]);
        }
        buffer.append("}");
    }

    public static void packSBCCapabilities(Buffer buffer, SBCCapabilities sBCCapabilities) {
        if (sBCCapabilities == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carkombi.SBCCapabilities.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(sBCCapabilities.shiftUpIndication));
        buffer.append(":");
        buffer.append(Integer.toString(sBCCapabilities.speedWarning));
        buffer.append(":");
        buffer.append(Integer.toString(sBCCapabilities.bCMenue1));
        buffer.append(":");
        buffer.append(Integer.toString(sBCCapabilities.bCMenue2));
        buffer.append("}");
    }

    public static void packSBCCapabilitiesArray(Buffer buffer, SBCCapabilities[] sBCCapabilitiesArray) {
        if (sBCCapabilitiesArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carkombi.SBCCapabilities.class.getName());
        buffer.append("[]");
        for (int i = 0; i < sBCCapabilitiesArray.length; ++i) {
            buffer.append(":");
            Transport_carkombi.packSBCCapabilities(buffer, sBCCapabilitiesArray[i]);
        }
        buffer.append("}");
    }

    public static void packSBCMenueDisplayCapabilities(Buffer buffer, SBCMenueDisplayCapabilities sBCMenueDisplayCapabilities) {
        if (sBCMenueDisplayCapabilities == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carkombi.SBCMenueDisplayCapabilities.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(sBCMenueDisplayCapabilities.averageConsumption1));
        buffer.append(":");
        buffer.append(Integer.toString(sBCMenueDisplayCapabilities.averageSpeed1));
        buffer.append(":");
        buffer.append(Integer.toString(sBCMenueDisplayCapabilities.displayDistance1));
        buffer.append(":");
        buffer.append(Integer.toString(sBCMenueDisplayCapabilities.drivingTime1));
        buffer.append(":");
        buffer.append(Integer.toString(sBCMenueDisplayCapabilities.averageConsumption2));
        buffer.append(":");
        buffer.append(Integer.toString(sBCMenueDisplayCapabilities.averageSpeed2));
        buffer.append(":");
        buffer.append(Integer.toString(sBCMenueDisplayCapabilities.displayDistance2));
        buffer.append(":");
        buffer.append(Integer.toString(sBCMenueDisplayCapabilities.drivingTime2));
        buffer.append(":");
        buffer.append(Integer.toString(sBCMenueDisplayCapabilities.actualConsumption1));
        buffer.append(":");
        buffer.append(Integer.toString(sBCMenueDisplayCapabilities.cruisingRange1));
        buffer.append(":");
        buffer.append(Integer.toString(sBCMenueDisplayCapabilities.actualConsumption2));
        buffer.append(":");
        buffer.append(Integer.toString(sBCMenueDisplayCapabilities.cruisingRange2));
        buffer.append(":");
        buffer.append(Integer.toString(sBCMenueDisplayCapabilities.bCLevel));
        buffer.append(":");
        buffer.append(Integer.toString(sBCMenueDisplayCapabilities.displayOilTemp));
        buffer.append(":");
        buffer.append(Integer.toString(sBCMenueDisplayCapabilities.displayDigSpeed));
        buffer.append(":");
        buffer.append(Integer.toString(sBCMenueDisplayCapabilities.displayStopWatch));
        buffer.append("}");
    }

    public static void packSBCMenueDisplayCapabilitiesArray(Buffer buffer, SBCMenueDisplayCapabilities[] sBCMenueDisplayCapabilitiesArray) {
        if (sBCMenueDisplayCapabilitiesArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carkombi.SBCMenueDisplayCapabilities.class.getName());
        buffer.append("[]");
        for (int i = 0; i < sBCMenueDisplayCapabilitiesArray.length; ++i) {
            buffer.append(":");
            Transport_carkombi.packSBCMenueDisplayCapabilities(buffer, sBCMenueDisplayCapabilitiesArray[i]);
        }
        buffer.append("}");
    }

    public static void packSBCWarningSpeed(Buffer buffer, SBCWarningSpeed sBCWarningSpeed) {
        if (sBCWarningSpeed == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carkombi.SBCWarningSpeed.class.getName());
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(sBCWarningSpeed.speedWarningState));
        buffer.append(":");
        buffer.append(Integer.toString(sBCWarningSpeed.speedWarningUnit));
        buffer.append(":");
        buffer.append(Short.toString(sBCWarningSpeed.speedWarning));
        buffer.append("}");
    }

    public static void packSBCWarningSpeedArray(Buffer buffer, SBCWarningSpeed[] sBCWarningSpeedArray) {
        if (sBCWarningSpeedArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carkombi.SBCWarningSpeed.class.getName());
        buffer.append("[]");
        for (int i = 0; i < sBCWarningSpeedArray.length; ++i) {
            buffer.append(":");
            Transport_carkombi.packSBCWarningSpeed(buffer, sBCWarningSpeedArray[i]);
        }
        buffer.append("}");
    }

    public static void packSBordComputerDisplayData(Buffer buffer, SBordComputerDisplayData sBordComputerDisplayData) {
        if (sBordComputerDisplayData == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carkombi.SBordComputerDisplayData.class.getName());
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(sBordComputerDisplayData.averageConsumption1));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(sBordComputerDisplayData.averageSpeed1));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(sBordComputerDisplayData.displayDistance1));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(sBordComputerDisplayData.drivingTime1));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(sBordComputerDisplayData.averageConsumption2));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(sBordComputerDisplayData.averageSpeed2));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(sBordComputerDisplayData.displayDistance2));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(sBordComputerDisplayData.drivingTime2));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(sBordComputerDisplayData.actualConsumption1));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(sBordComputerDisplayData.cruisingRange1));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(sBordComputerDisplayData.actualConsumption2));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(sBordComputerDisplayData.cruisingRange2));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(sBordComputerDisplayData.bCLevel));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(sBordComputerDisplayData.displayOilTemp));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(sBordComputerDisplayData.displayDigSpeed));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(sBordComputerDisplayData.displayStopWatch));
        buffer.append("}");
    }

    public static void packSBordComputerDisplayDataArray(Buffer buffer, SBordComputerDisplayData[] sBordComputerDisplayDataArray) {
        if (sBordComputerDisplayDataArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carkombi.SBordComputerDisplayData.class.getName());
        buffer.append("[]");
        for (int i = 0; i < sBordComputerDisplayDataArray.length; ++i) {
            buffer.append(":");
            Transport_carkombi.packSBordComputerDisplayData(buffer, sBordComputerDisplayDataArray[i]);
        }
        buffer.append("}");
    }

    public static void packSClockDate(Buffer buffer, SClockDate sClockDate) {
        if (sClockDate == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carkombi.SClockDate.class.getName());
        buffer.append(":");
        buffer.append(Short.toString(sClockDate.year));
        buffer.append(":");
        buffer.append(Short.toString(sClockDate.monath));
        buffer.append(":");
        buffer.append(Short.toString(sClockDate.day));
        buffer.append("}");
    }

    public static void packSClockDateArray(Buffer buffer, SClockDate[] sClockDateArray) {
        if (sClockDateArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carkombi.SClockDate.class.getName());
        buffer.append("[]");
        for (int i = 0; i < sClockDateArray.length; ++i) {
            buffer.append(":");
            Transport_carkombi.packSClockDate(buffer, sClockDateArray[i]);
        }
        buffer.append("}");
    }

    public static void packSClockModus(Buffer buffer, SClockModus sClockModus) {
        if (sClockModus == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carkombi.SClockModus.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(sClockModus.clockSource));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(sClockModus.quarzAvailable));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(sClockModus.quarzOk));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(sClockModus.radioClockAvailable));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(sClockModus.radioReceiveOk));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(sClockModus.gPSClockAvailable));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(sClockModus.gPSClockReceiveOk));
        buffer.append("}");
    }

    public static void packSClockModusArray(Buffer buffer, SClockModus[] sClockModusArray) {
        if (sClockModusArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carkombi.SClockModus.class.getName());
        buffer.append("[]");
        for (int i = 0; i < sClockModusArray.length; ++i) {
            buffer.append(":");
            Transport_carkombi.packSClockModus(buffer, sClockModusArray[i]);
        }
        buffer.append("}");
    }

    public static void packSClockTime(Buffer buffer, SClockTime sClockTime) {
        if (sClockTime == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carkombi.SClockTime.class.getName());
        buffer.append(":");
        buffer.append(Short.toString(sClockTime.hours));
        buffer.append(":");
        buffer.append(Short.toString(sClockTime.minutes));
        buffer.append(":");
        buffer.append(Short.toString(sClockTime.secunds));
        buffer.append(":");
        buffer.append(Short.toString(sClockTime.timeZone));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(sClockTime.summerTime));
        buffer.append("}");
    }

    public static void packSClockTimeArray(Buffer buffer, SClockTime[] sClockTimeArray) {
        if (sClockTimeArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carkombi.SClockTime.class.getName());
        buffer.append("[]");
        for (int i = 0; i < sClockTimeArray.length; ++i) {
            buffer.append(":");
            Transport_carkombi.packSClockTime(buffer, sClockTimeArray[i]);
        }
        buffer.append("}");
    }

    public static void packSOilInspectionService(Buffer buffer, SOilInspectionService sOilInspectionService) {
        if (sOilInspectionService == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carkombi.SOilInspectionService.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(sOilInspectionService.oilTimeInspectionStatus));
        buffer.append(":");
        buffer.append(Long.toString(sOilInspectionService.oilTimeInspection));
        buffer.append(":");
        buffer.append(Integer.toString(sOilInspectionService.oilInspectionStatus));
        buffer.append(":");
        buffer.append(Long.toString(sOilInspectionService.oilDistanceInspection));
        buffer.append(":");
        buffer.append(Integer.toString(sOilInspectionService.oilDistanceInspectioUnit));
        buffer.append("}");
    }

    public static void packSOilInspectionServiceArray(Buffer buffer, SOilInspectionService[] sOilInspectionServiceArray) {
        if (sOilInspectionServiceArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carkombi.SOilInspectionService.class.getName());
        buffer.append("[]");
        for (int i = 0; i < sOilInspectionServiceArray.length; ++i) {
            buffer.append(":");
            Transport_carkombi.packSOilInspectionService(buffer, sOilInspectionServiceArray[i]);
        }
        buffer.append("}");
    }

    public static void packSResetBCParam(Buffer buffer, SResetBCParam sResetBCParam) {
        if (sResetBCParam == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carkombi.SResetBCParam.class.getName());
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(sResetBCParam.drivingDistance1));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(sResetBCParam.currentConsumption1));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(sResetBCParam.averageConsumption1));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(sResetBCParam.averageSpeed1));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(sResetBCParam.displayDistance1));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(sResetBCParam.drivingTime1));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(sResetBCParam.averageConsumption2));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(sResetBCParam.averageSpeed2));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(sResetBCParam.displayDistance2));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(sResetBCParam.drivingTime2));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(sResetBCParam.drivingDistance2));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(sResetBCParam.currentConsumption2));
        buffer.append("}");
    }

    public static void packSResetBCParamArray(Buffer buffer, SResetBCParam[] sResetBCParamArray) {
        if (sResetBCParamArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carkombi.SResetBCParam.class.getName());
        buffer.append("[]");
        for (int i = 0; i < sResetBCParamArray.length; ++i) {
            buffer.append(":");
            Transport_carkombi.packSResetBCParam(buffer, sResetBCParamArray[i]);
        }
        buffer.append("}");
    }

    public static void packSSIACapabilities(Buffer buffer, SSIACapabilities sSIACapabilities) {
        if (sSIACapabilities == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carkombi.SSIACapabilities.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(sSIACapabilities.serviceDistance));
        buffer.append(":");
        buffer.append(Integer.toString(sSIACapabilities.serviceTime));
        buffer.append(":");
        buffer.append(Integer.toString(sSIACapabilities.oilDistance));
        buffer.append(":");
        buffer.append(Integer.toString(sSIACapabilities.oilTime));
        buffer.append(":");
        buffer.append(Integer.toString(sSIACapabilities.oilReset));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(sSIACapabilities.sIAType));
        buffer.append("}");
    }

    public static void packSSIACapabilitiesArray(Buffer buffer, SSIACapabilities[] sSIACapabilitiesArray) {
        if (sSIACapabilitiesArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carkombi.SSIACapabilities.class.getName());
        buffer.append("[]");
        for (int i = 0; i < sSIACapabilitiesArray.length; ++i) {
            buffer.append(":");
            Transport_carkombi.packSSIACapabilities(buffer, sSIACapabilitiesArray[i]);
        }
        buffer.append("}");
    }

    public static void packSServiceInformation(Buffer buffer, SServiceInformation sServiceInformation) {
        if (sServiceInformation == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carkombi.SServiceInformation.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(sServiceInformation.statusServiceDistance));
        buffer.append(":");
        buffer.append(Integer.toString(sServiceInformation.distanceUnit));
        buffer.append(":");
        buffer.append(Long.toString(sServiceInformation.serviceDistance));
        buffer.append(":");
        buffer.append(Integer.toString(sServiceInformation.statusServiceTime));
        buffer.append(":");
        buffer.append(Long.toString(sServiceInformation.serviceTime));
        buffer.append("}");
    }

    public static void packSServiceInformationArray(Buffer buffer, SServiceInformation[] sServiceInformationArray) {
        if (sServiceInformationArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carkombi.SServiceInformation.class.getName());
        buffer.append("[]");
        for (int i = 0; i < sServiceInformationArray.length; ++i) {
            buffer.append(":");
            Transport_carkombi.packSServiceInformation(buffer, sServiceInformationArray[i]);
        }
        buffer.append("}");
    }

    public static void packSSettingsCapabilities(Buffer buffer, SSettingsCapabilities sSettingsCapabilities) {
        if (sSettingsCapabilities == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carkombi.SSettingsCapabilities.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(sSettingsCapabilities.date));
        buffer.append(":");
        buffer.append(Integer.toString(sSettingsCapabilities.dateFormat));
        buffer.append(":");
        buffer.append(Integer.toString(sSettingsCapabilities.clock));
        buffer.append(":");
        buffer.append(Integer.toString(sSettingsCapabilities.clockFormat));
        buffer.append(":");
        buffer.append(Integer.toString(sSettingsCapabilities.clockSource));
        buffer.append(":");
        buffer.append(Integer.toString(sSettingsCapabilities.language));
        buffer.append(":");
        buffer.append(Integer.toString(sSettingsCapabilities.temperatureUnit));
        buffer.append(":");
        buffer.append(Integer.toString(sSettingsCapabilities.distanceUnit));
        buffer.append(":");
        buffer.append(Integer.toString(sSettingsCapabilities.distanceSpeedUnit));
        buffer.append(":");
        buffer.append(Integer.toString(sSettingsCapabilities.pressureUnit));
        buffer.append(":");
        buffer.append(Integer.toString(sSettingsCapabilities.volumeUnit));
        buffer.append(":");
        buffer.append(Integer.toString(sSettingsCapabilities.consumptionUnit));
        buffer.append("}");
    }

    public static void packSSettingsCapabilitiesArray(Buffer buffer, SSettingsCapabilities[] sSettingsCapabilitiesArray) {
        if (sSettingsCapabilitiesArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carkombi.SSettingsCapabilities.class.getName());
        buffer.append("[]");
        for (int i = 0; i < sSettingsCapabilitiesArray.length; ++i) {
            buffer.append(":");
            Transport_carkombi.packSSettingsCapabilities(buffer, sSettingsCapabilitiesArray[i]);
        }
        buffer.append("}");
    }

}

