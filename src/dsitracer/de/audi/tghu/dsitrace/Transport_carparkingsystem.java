/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.carparkingsystem.DistanceValuesFront
 *  org.dsi.ifc.carparkingsystem.DistanceValuesRear
 *  org.dsi.ifc.carparkingsystem.ParkingSystemCapabilities
 *  org.dsi.ifc.carparkingsystem.RVCInfo
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.TransportUtils;
import org.dsi.ifc.carparkingsystem.DistanceValuesFront;
import org.dsi.ifc.carparkingsystem.DistanceValuesRear;
import org.dsi.ifc.carparkingsystem.ParkingSystemCapabilities;
import org.dsi.ifc.carparkingsystem.RVCInfo;

public final class Transport_carparkingsystem
extends TransportUtils {

    public static void packDistanceValuesFront(Buffer buffer, DistanceValuesFront distanceValuesFront) {
        if (distanceValuesFront == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carparkingsystem.DistanceValuesFront.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(distanceValuesFront.distanceLeft));
        buffer.append(":");
        buffer.append(Integer.toString(distanceValuesFront.distanceMiddleLeft));
        buffer.append(":");
        buffer.append(Integer.toString(distanceValuesFront.distanceMiddleRight));
        buffer.append(":");
        buffer.append(Integer.toString(distanceValuesFront.distanceRight));
        buffer.append("}");
    }

    public static void packDistanceValuesFrontArray(Buffer buffer, DistanceValuesFront[] distanceValuesFrontArray) {
        if (distanceValuesFrontArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carparkingsystem.DistanceValuesFront.class.getName());
        buffer.append("[]");
        for (int i = 0; i < distanceValuesFrontArray.length; ++i) {
            buffer.append(":");
            Transport_carparkingsystem.packDistanceValuesFront(buffer, distanceValuesFrontArray[i]);
        }
        buffer.append("}");
    }

    public static void packDistanceValuesRear(Buffer buffer, DistanceValuesRear distanceValuesRear) {
        if (distanceValuesRear == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carparkingsystem.DistanceValuesRear.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(distanceValuesRear.distanceLeft));
        buffer.append(":");
        buffer.append(Integer.toString(distanceValuesRear.distanceMiddleLeft));
        buffer.append(":");
        buffer.append(Integer.toString(distanceValuesRear.distanceMiddleRight));
        buffer.append(":");
        buffer.append(Integer.toString(distanceValuesRear.distanceRight));
        buffer.append("}");
    }

    public static void packDistanceValuesRearArray(Buffer buffer, DistanceValuesRear[] distanceValuesRearArray) {
        if (distanceValuesRearArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carparkingsystem.DistanceValuesRear.class.getName());
        buffer.append("[]");
        for (int i = 0; i < distanceValuesRearArray.length; ++i) {
            buffer.append(":");
            Transport_carparkingsystem.packDistanceValuesRear(buffer, distanceValuesRearArray[i]);
        }
        buffer.append("}");
    }

    public static void packParkingSystemCapabilities(Buffer buffer, ParkingSystemCapabilities parkingSystemCapabilities) {
        if (parkingSystemCapabilities == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carparkingsystem.ParkingSystemCapabilities.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(parkingSystemCapabilities.parkingSystemFront));
        buffer.append(":");
        buffer.append(Integer.toString(parkingSystemCapabilities.parkingSystemRear));
        buffer.append(":");
        buffer.append(Integer.toString(parkingSystemCapabilities.opticalParkingSystem));
        buffer.append(":");
        buffer.append(Integer.toString(parkingSystemCapabilities.rearviewCamera));
        buffer.append(":");
        buffer.append(Integer.toString(parkingSystemCapabilities.aPSMute));
        buffer.append(":");
        buffer.append(Integer.toString(parkingSystemCapabilities.entertainmentVolume));
        buffer.append(":");
        buffer.append(Integer.toString(parkingSystemCapabilities.sideviewCamera));
        buffer.append("}");
    }

    public static void packParkingSystemCapabilitiesArray(Buffer buffer, ParkingSystemCapabilities[] parkingSystemCapabilitiesArray) {
        if (parkingSystemCapabilitiesArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carparkingsystem.ParkingSystemCapabilities.class.getName());
        buffer.append("[]");
        for (int i = 0; i < parkingSystemCapabilitiesArray.length; ++i) {
            buffer.append(":");
            Transport_carparkingsystem.packParkingSystemCapabilities(buffer, parkingSystemCapabilitiesArray[i]);
        }
        buffer.append("}");
    }

    public static void packRVCInfo(Buffer buffer, RVCInfo rVCInfo) {
        if (rVCInfo == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carparkingsystem.RVCInfo.class.getName());
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(rVCInfo.trailerHitched));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(rVCInfo.trunkOpen));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(rVCInfo.speedToHigh));
        buffer.append("}");
    }

    public static void packRVCInfoArray(Buffer buffer, RVCInfo[] rVCInfoArray) {
        if (rVCInfoArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carparkingsystem.RVCInfo.class.getName());
        buffer.append("[]");
        for (int i = 0; i < rVCInfoArray.length; ++i) {
            buffer.append(":");
            Transport_carparkingsystem.packRVCInfo(buffer, rVCInfoArray[i]);
        }
        buffer.append("}");
    }

}

