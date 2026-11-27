/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.carcomfort.DoorLockingCapabilities
 *  org.dsi.ifc.carcomfort.DoorLockingComfort
 *  org.dsi.ifc.carcomfort.DoorLockingFunctionality
 *  org.dsi.ifc.carcomfort.RDKCapabilities
 *  org.dsi.ifc.carcomfort.RDKCurrentPressures
 *  org.dsi.ifc.carcomfort.RDKCurrentTemperatures
 *  org.dsi.ifc.carcomfort.RDKSensorStatus
 *  org.dsi.ifc.carcomfort.RDKTargetPressures
 *  org.dsi.ifc.carcomfort.RDKTireMask
 *  org.dsi.ifc.carcomfort.RDKTireStatus
 *  org.dsi.ifc.carcomfort.SeatMemory
 *  org.dsi.ifc.carcomfort.SeatmemoryCapabilities
 *  org.dsi.ifc.carcomfort.WiperCapabilities
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.TransportUtils;
import org.dsi.ifc.carcomfort.DoorLockingCapabilities;
import org.dsi.ifc.carcomfort.DoorLockingComfort;
import org.dsi.ifc.carcomfort.DoorLockingFunctionality;
import org.dsi.ifc.carcomfort.RDKCapabilities;
import org.dsi.ifc.carcomfort.RDKCurrentPressures;
import org.dsi.ifc.carcomfort.RDKCurrentTemperatures;
import org.dsi.ifc.carcomfort.RDKSensorStatus;
import org.dsi.ifc.carcomfort.RDKTargetPressures;
import org.dsi.ifc.carcomfort.RDKTireMask;
import org.dsi.ifc.carcomfort.RDKTireStatus;
import org.dsi.ifc.carcomfort.SeatMemory;
import org.dsi.ifc.carcomfort.SeatmemoryCapabilities;
import org.dsi.ifc.carcomfort.WiperCapabilities;

public final class Transport_carcomfort
extends TransportUtils {

    public static void packDoorLockingCapabilities(Buffer buffer, DoorLockingCapabilities doorLockingCapabilities) {
        if (doorLockingCapabilities == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carcomfort.DoorLockingCapabilities.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(doorLockingCapabilities.numberOfDoors));
        buffer.append(":");
        buffer.append(Integer.toString(doorLockingCapabilities.numberOfWindows));
        buffer.append(":");
        buffer.append(Integer.toString(doorLockingCapabilities.heckRollo));
        buffer.append(":");
        buffer.append(Integer.toString(doorLockingCapabilities.heckLock));
        buffer.append(":");
        buffer.append(Integer.toString(doorLockingCapabilities.autoLock));
        buffer.append(":");
        buffer.append(Integer.toString(doorLockingCapabilities.mirrorProtection));
        buffer.append(":");
        buffer.append(Integer.toString(doorLockingCapabilities.theftWarning));
        buffer.append(":");
        buffer.append(Integer.toString(doorLockingCapabilities.comfortOpenFront));
        buffer.append(":");
        buffer.append(Integer.toString(doorLockingCapabilities.comfortOpenRear));
        buffer.append(":");
        buffer.append(Integer.toString(doorLockingCapabilities.comfortOpenSunRoof));
        buffer.append(":");
        buffer.append(Integer.toString(doorLockingCapabilities.doorlockingRearDoorLeft));
        buffer.append(":");
        buffer.append(Integer.toString(doorLockingCapabilities.doorlockingRearDoorRight));
        buffer.append(":");
        buffer.append(Integer.toString(doorLockingCapabilities.doorlockingOneDoor));
        buffer.append(":");
        buffer.append(Integer.toString(doorLockingCapabilities.doorlockingCoDriver));
        buffer.append("}");
    }

    public static void packDoorLockingCapabilitiesArray(Buffer buffer, DoorLockingCapabilities[] doorLockingCapabilitiesArray) {
        if (doorLockingCapabilitiesArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carcomfort.DoorLockingCapabilities.class.getName());
        buffer.append("[]");
        for (int i = 0; i < doorLockingCapabilitiesArray.length; ++i) {
            buffer.append(":");
            Transport_carcomfort.packDoorLockingCapabilities(buffer, doorLockingCapabilitiesArray[i]);
        }
        buffer.append("}");
    }

    public static void packDoorLockingComfort(Buffer buffer, DoorLockingComfort doorLockingComfort) {
        if (doorLockingComfort == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carcomfort.DoorLockingComfort.class.getName());
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(doorLockingComfort.frontDoors));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(doorLockingComfort.rearDoors));
        buffer.append("}");
    }

    public static void packDoorLockingComfortArray(Buffer buffer, DoorLockingComfort[] doorLockingComfortArray) {
        if (doorLockingComfortArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carcomfort.DoorLockingComfort.class.getName());
        buffer.append("[]");
        for (int i = 0; i < doorLockingComfortArray.length; ++i) {
            buffer.append(":");
            Transport_carcomfort.packDoorLockingComfort(buffer, doorLockingComfortArray[i]);
        }
        buffer.append("}");
    }

    public static void packDoorLockingFunctionality(Buffer buffer, DoorLockingFunctionality doorLockingFunctionality) {
        if (doorLockingFunctionality == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carcomfort.DoorLockingFunctionality.class.getName());
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(doorLockingFunctionality.coDriverDoor));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(doorLockingFunctionality.doorRearLeft));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(doorLockingFunctionality.doorRearRight));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(doorLockingFunctionality.oneDoor));
        buffer.append("}");
    }

    public static void packDoorLockingFunctionalityArray(Buffer buffer, DoorLockingFunctionality[] doorLockingFunctionalityArray) {
        if (doorLockingFunctionalityArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carcomfort.DoorLockingFunctionality.class.getName());
        buffer.append("[]");
        for (int i = 0; i < doorLockingFunctionalityArray.length; ++i) {
            buffer.append(":");
            Transport_carcomfort.packDoorLockingFunctionality(buffer, doorLockingFunctionalityArray[i]);
        }
        buffer.append("}");
    }

    public static void packRDKCapabilities(Buffer buffer, RDKCapabilities rDKCapabilities) {
        if (rDKCapabilities == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carcomfort.RDKCapabilities.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(rDKCapabilities.displayMode));
        buffer.append(":");
        buffer.append(Integer.toString(rDKCapabilities.displayPressure));
        buffer.append(":");
        buffer.append(Integer.toString(rDKCapabilities.savePressureValues));
        buffer.append(":");
        buffer.append(Integer.toString(rDKCapabilities.educateSensors));
        buffer.append(":");
        buffer.append(Integer.toString(rDKCapabilities.system));
        buffer.append(":");
        Transport_carcomfort.packRDKTireMask(buffer, rDKCapabilities.tireMask);
        buffer.append("}");
    }

    public static void packRDKCapabilitiesArray(Buffer buffer, RDKCapabilities[] rDKCapabilitiesArray) {
        if (rDKCapabilitiesArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carcomfort.RDKCapabilities.class.getName());
        buffer.append("[]");
        for (int i = 0; i < rDKCapabilitiesArray.length; ++i) {
            buffer.append(":");
            Transport_carcomfort.packRDKCapabilities(buffer, rDKCapabilitiesArray[i]);
        }
        buffer.append("}");
    }

    public static void packRDKCurrentPressures(Buffer buffer, RDKCurrentPressures rDKCurrentPressures) {
        if (rDKCurrentPressures == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carcomfort.RDKCurrentPressures.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(rDKCurrentPressures.frontLeftTire));
        buffer.append(":");
        buffer.append(Integer.toString(rDKCurrentPressures.frontRightTire));
        buffer.append(":");
        buffer.append(Integer.toString(rDKCurrentPressures.rearLeftTire));
        buffer.append(":");
        buffer.append(Integer.toString(rDKCurrentPressures.rearRightTire));
        buffer.append(":");
        buffer.append(Integer.toString(rDKCurrentPressures.spareWheel));
        buffer.append(":");
        buffer.append(Integer.toString(rDKCurrentPressures.pressureUnit));
        buffer.append("}");
    }

    public static void packRDKCurrentPressuresArray(Buffer buffer, RDKCurrentPressures[] rDKCurrentPressuresArray) {
        if (rDKCurrentPressuresArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carcomfort.RDKCurrentPressures.class.getName());
        buffer.append("[]");
        for (int i = 0; i < rDKCurrentPressuresArray.length; ++i) {
            buffer.append(":");
            Transport_carcomfort.packRDKCurrentPressures(buffer, rDKCurrentPressuresArray[i]);
        }
        buffer.append("}");
    }

    public static void packRDKCurrentTemperatures(Buffer buffer, RDKCurrentTemperatures rDKCurrentTemperatures) {
        if (rDKCurrentTemperatures == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carcomfort.RDKCurrentTemperatures.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(rDKCurrentTemperatures.frontLeftTire));
        buffer.append(":");
        buffer.append(Integer.toString(rDKCurrentTemperatures.frontRightTire));
        buffer.append(":");
        buffer.append(Integer.toString(rDKCurrentTemperatures.rearLeftTire));
        buffer.append(":");
        buffer.append(Integer.toString(rDKCurrentTemperatures.rearRightTire));
        buffer.append(":");
        buffer.append(Integer.toString(rDKCurrentTemperatures.spareWheel));
        buffer.append(":");
        buffer.append(Integer.toString(rDKCurrentTemperatures.tempUnit));
        buffer.append("}");
    }

    public static void packRDKCurrentTemperaturesArray(Buffer buffer, RDKCurrentTemperatures[] rDKCurrentTemperaturesArray) {
        if (rDKCurrentTemperaturesArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carcomfort.RDKCurrentTemperatures.class.getName());
        buffer.append("[]");
        for (int i = 0; i < rDKCurrentTemperaturesArray.length; ++i) {
            buffer.append(":");
            Transport_carcomfort.packRDKCurrentTemperatures(buffer, rDKCurrentTemperaturesArray[i]);
        }
        buffer.append("}");
    }

    public static void packRDKSensorStatus(Buffer buffer, RDKSensorStatus rDKSensorStatus) {
        if (rDKSensorStatus == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carcomfort.RDKSensorStatus.class.getName());
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(rDKSensorStatus.frontLeftSensor));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(rDKSensorStatus.frontRightSensor));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(rDKSensorStatus.rearLeftSensor));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(rDKSensorStatus.rearRightSensor));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(rDKSensorStatus.spareWheel));
        buffer.append("}");
    }

    public static void packRDKSensorStatusArray(Buffer buffer, RDKSensorStatus[] rDKSensorStatusArray) {
        if (rDKSensorStatusArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carcomfort.RDKSensorStatus.class.getName());
        buffer.append("[]");
        for (int i = 0; i < rDKSensorStatusArray.length; ++i) {
            buffer.append(":");
            Transport_carcomfort.packRDKSensorStatus(buffer, rDKSensorStatusArray[i]);
        }
        buffer.append("}");
    }

    public static void packRDKTargetPressures(Buffer buffer, RDKTargetPressures rDKTargetPressures) {
        if (rDKTargetPressures == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carcomfort.RDKTargetPressures.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(rDKTargetPressures.frontLeftTire));
        buffer.append(":");
        buffer.append(Integer.toString(rDKTargetPressures.frontRightTire));
        buffer.append(":");
        buffer.append(Integer.toString(rDKTargetPressures.rearLeftTire));
        buffer.append(":");
        buffer.append(Integer.toString(rDKTargetPressures.rearRightTire));
        buffer.append(":");
        buffer.append(Integer.toString(rDKTargetPressures.spareWheel));
        buffer.append(":");
        buffer.append(Integer.toString(rDKTargetPressures.pressureUnit));
        buffer.append("}");
    }

    public static void packRDKTargetPressuresArray(Buffer buffer, RDKTargetPressures[] rDKTargetPressuresArray) {
        if (rDKTargetPressuresArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carcomfort.RDKTargetPressures.class.getName());
        buffer.append("[]");
        for (int i = 0; i < rDKTargetPressuresArray.length; ++i) {
            buffer.append(":");
            Transport_carcomfort.packRDKTargetPressures(buffer, rDKTargetPressuresArray[i]);
        }
        buffer.append("}");
    }

    public static void packRDKTireMask(Buffer buffer, RDKTireMask rDKTireMask) {
        if (rDKTireMask == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carcomfort.RDKTireMask.class.getName());
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(rDKTireMask.frontLeftTire));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(rDKTireMask.frontRightTire));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(rDKTireMask.rearLeftTire));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(rDKTireMask.rearRightTire));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(rDKTireMask.spareWheel));
        buffer.append("}");
    }

    public static void packRDKTireMaskArray(Buffer buffer, RDKTireMask[] rDKTireMaskArray) {
        if (rDKTireMaskArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carcomfort.RDKTireMask.class.getName());
        buffer.append("[]");
        for (int i = 0; i < rDKTireMaskArray.length; ++i) {
            buffer.append(":");
            Transport_carcomfort.packRDKTireMask(buffer, rDKTireMaskArray[i]);
        }
        buffer.append("}");
    }

    public static void packRDKTireStatus(Buffer buffer, RDKTireStatus rDKTireStatus) {
        if (rDKTireStatus == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carcomfort.RDKTireStatus.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(rDKTireStatus.frontLeftTire));
        buffer.append(":");
        buffer.append(Integer.toString(rDKTireStatus.frontRightTire));
        buffer.append(":");
        buffer.append(Integer.toString(rDKTireStatus.rearLeftTire));
        buffer.append(":");
        buffer.append(Integer.toString(rDKTireStatus.rearRightTire));
        buffer.append(":");
        buffer.append(Integer.toString(rDKTireStatus.spareWheel));
        buffer.append("}");
    }

    public static void packRDKTireStatusArray(Buffer buffer, RDKTireStatus[] rDKTireStatusArray) {
        if (rDKTireStatusArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carcomfort.RDKTireStatus.class.getName());
        buffer.append("[]");
        for (int i = 0; i < rDKTireStatusArray.length; ++i) {
            buffer.append(":");
            Transport_carcomfort.packRDKTireStatus(buffer, rDKTireStatusArray[i]);
        }
        buffer.append("}");
    }

    public static void packSeatMemory(Buffer buffer, SeatMemory seatMemory) {
        if (seatMemory == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carcomfort.SeatMemory.class.getName());
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(seatMemory.fPIUserMemory0));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(seatMemory.fPIUserMemory1));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(seatMemory.fPIUserMemory2));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(seatMemory.fPIUserMemory3));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(seatMemory.radioKeyMemory0));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(seatMemory.radioKeyMemory1));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(seatMemory.radioKeyMemory2));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(seatMemory.radioKeyMemory3));
        buffer.append("}");
    }

    public static void packSeatMemoryArray(Buffer buffer, SeatMemory[] seatMemoryArray) {
        if (seatMemoryArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carcomfort.SeatMemory.class.getName());
        buffer.append("[]");
        for (int i = 0; i < seatMemoryArray.length; ++i) {
            buffer.append(":");
            Transport_carcomfort.packSeatMemory(buffer, seatMemoryArray[i]);
        }
        buffer.append("}");
    }

    public static void packSeatmemoryCapabilities(Buffer buffer, SeatmemoryCapabilities seatmemoryCapabilities) {
        if (seatmemoryCapabilities == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carcomfort.SeatmemoryCapabilities.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(seatmemoryCapabilities.seatmemoryFront));
        buffer.append(":");
        buffer.append(Integer.toString(seatmemoryCapabilities.seatmemoryRear));
        buffer.append(":");
        buffer.append(Integer.toString(seatmemoryCapabilities.comfortSideView));
        buffer.append(":");
        buffer.append(Integer.toString(seatmemoryCapabilities.couchPosition));
        buffer.append(":");
        buffer.append(Integer.toString(seatmemoryCapabilities.seatSymmetry));
        buffer.append(":");
        buffer.append(Integer.toString(seatmemoryCapabilities.coDriverSeatSwitcher));
        buffer.append(":");
        buffer.append(Integer.toString(seatmemoryCapabilities.seatmemoryRearLeft));
        buffer.append(":");
        buffer.append(Integer.toString(seatmemoryCapabilities.seatmemoryRearRight));
        buffer.append("}");
    }

    public static void packSeatmemoryCapabilitiesArray(Buffer buffer, SeatmemoryCapabilities[] seatmemoryCapabilitiesArray) {
        if (seatmemoryCapabilitiesArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carcomfort.SeatmemoryCapabilities.class.getName());
        buffer.append("[]");
        for (int i = 0; i < seatmemoryCapabilitiesArray.length; ++i) {
            buffer.append(":");
            Transport_carcomfort.packSeatmemoryCapabilities(buffer, seatmemoryCapabilitiesArray[i]);
        }
        buffer.append("}");
    }

    public static void packWiperCapabilities(Buffer buffer, WiperCapabilities wiperCapabilities) {
        if (wiperCapabilities == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carcomfort.WiperCapabilities.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(wiperCapabilities.servicePosition));
        buffer.append(":");
        buffer.append(Integer.toString(wiperCapabilities.winterPosition));
        buffer.append(":");
        buffer.append(Integer.toString(wiperCapabilities.tearsWiping));
        buffer.append(":");
        buffer.append(Integer.toString(wiperCapabilities.rearWiping));
        buffer.append(":");
        buffer.append(Integer.toString(wiperCapabilities.rainSensor));
        buffer.append(":");
        buffer.append(Integer.toString(wiperCapabilities.rainSensorConfig));
        buffer.append("}");
    }

    public static void packWiperCapabilitiesArray(Buffer buffer, WiperCapabilities[] wiperCapabilitiesArray) {
        if (wiperCapabilitiesArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carcomfort.WiperCapabilities.class.getName());
        buffer.append("[]");
        for (int i = 0; i < wiperCapabilitiesArray.length; ++i) {
            buffer.append(":");
            Transport_carcomfort.packWiperCapabilities(buffer, wiperCapabilitiesArray[i]);
        }
        buffer.append("}");
    }

}

