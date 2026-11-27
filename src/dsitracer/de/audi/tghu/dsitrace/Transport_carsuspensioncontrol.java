/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.carsuspensioncontrol.AirSuspensionCapabilities
 *  org.dsi.ifc.carsuspensioncontrol.CharismaCapabilities
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.TransportUtils;
import org.dsi.ifc.carsuspensioncontrol.AirSuspensionCapabilities;
import org.dsi.ifc.carsuspensioncontrol.CharismaCapabilities;

public final class Transport_carsuspensioncontrol
extends TransportUtils {

    public static void packAirSuspensionCapabilities(Buffer buffer, AirSuspensionCapabilities airSuspensionCapabilities) {
        if (airSuspensionCapabilities == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carsuspensioncontrol.AirSuspensionCapabilities.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(airSuspensionCapabilities.deviceInfo));
        buffer.append(":");
        buffer.append(Integer.toString(airSuspensionCapabilities.modelInfo));
        buffer.append(":");
        buffer.append(Integer.toString(airSuspensionCapabilities.trailermode));
        buffer.append(":");
        buffer.append(Integer.toString(airSuspensionCapabilities.carJackMode));
        buffer.append(":");
        buffer.append(Integer.toString(airSuspensionCapabilities.loadingMode));
        buffer.append(":");
        buffer.append(Integer.toString(airSuspensionCapabilities.profileHighMode1));
        buffer.append(":");
        buffer.append(Integer.toString(airSuspensionCapabilities.profileHighMode2));
        buffer.append(":");
        buffer.append(Integer.toString(airSuspensionCapabilities.profileSportMode1));
        buffer.append(":");
        buffer.append(Integer.toString(airSuspensionCapabilities.profileSportMode2));
        buffer.append(":");
        buffer.append(Integer.toString(airSuspensionCapabilities.profileDynamicMode));
        buffer.append(":");
        buffer.append(Integer.toString(airSuspensionCapabilities.profileComfortMode));
        buffer.append(":");
        buffer.append(Integer.toString(airSuspensionCapabilities.profileAutomaticMode));
        buffer.append(":");
        buffer.append(Integer.toString(airSuspensionCapabilities.profileDRC1));
        buffer.append(":");
        buffer.append(Integer.toString(airSuspensionCapabilities.profileDRC2));
        buffer.append(":");
        buffer.append(Integer.toString(airSuspensionCapabilities.profileDRC3));
        buffer.append("}");
    }

    public static void packAirSuspensionCapabilitiesArray(Buffer buffer, AirSuspensionCapabilities[] airSuspensionCapabilitiesArray) {
        if (airSuspensionCapabilitiesArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carsuspensioncontrol.AirSuspensionCapabilities.class.getName());
        buffer.append("[]");
        for (int i = 0; i < airSuspensionCapabilitiesArray.length; ++i) {
            buffer.append(":");
            Transport_carsuspensioncontrol.packAirSuspensionCapabilities(buffer, airSuspensionCapabilitiesArray[i]);
        }
        buffer.append("}");
    }

    public static void packCharismaCapabilities(Buffer buffer, CharismaCapabilities charismaCapabilities) {
        if (charismaCapabilities == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carsuspensioncontrol.CharismaCapabilities.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(charismaCapabilities.driveConcept));
        buffer.append(":");
        buffer.append(Integer.toString(charismaCapabilities.steering));
        buffer.append(":");
        buffer.append(Integer.toString(charismaCapabilities.suspensionControl));
        buffer.append(":");
        buffer.append(Integer.toString(charismaCapabilities.quattroSport));
        buffer.append(":");
        buffer.append(Integer.toString(charismaCapabilities.automaticGear));
        buffer.append(":");
        buffer.append(Integer.toString(charismaCapabilities.dynamicSteering));
        buffer.append("}");
    }

    public static void packCharismaCapabilitiesArray(Buffer buffer, CharismaCapabilities[] charismaCapabilitiesArray) {
        if (charismaCapabilitiesArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carsuspensioncontrol.CharismaCapabilities.class.getName());
        buffer.append("[]");
        for (int i = 0; i < charismaCapabilitiesArray.length; ++i) {
            buffer.append(":");
            Transport_carsuspensioncontrol.packCharismaCapabilities(buffer, charismaCapabilitiesArray[i]);
        }
        buffer.append("}");
    }

}

