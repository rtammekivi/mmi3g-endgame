/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.carlight.ExtLightCapabilities
 *  org.dsi.ifc.carlight.IntLightCapabilities
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.TransportUtils;
import org.dsi.ifc.carlight.ExtLightCapabilities;
import org.dsi.ifc.carlight.IntLightCapabilities;

public final class Transport_carlight
extends TransportUtils {

    public static void packExtLightCapabilities(Buffer buffer, ExtLightCapabilities extLightCapabilities) {
        if (extLightCapabilities == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carlight.ExtLightCapabilities.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(extLightCapabilities.comingHome));
        buffer.append(":");
        buffer.append(Integer.toString(extLightCapabilities.leavingHome));
        buffer.append(":");
        buffer.append(Integer.toString(extLightCapabilities.switchOnSensitivity));
        buffer.append(":");
        buffer.append(Integer.toString(extLightCapabilities.fullBeam));
        buffer.append(":");
        buffer.append(Integer.toString(extLightCapabilities.dayLight));
        buffer.append(":");
        buffer.append(Integer.toString(extLightCapabilities.touristLight));
        buffer.append("}");
    }

    public static void packExtLightCapabilitiesArray(Buffer buffer, ExtLightCapabilities[] extLightCapabilitiesArray) {
        if (extLightCapabilitiesArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carlight.ExtLightCapabilities.class.getName());
        buffer.append("[]");
        for (int i = 0; i < extLightCapabilitiesArray.length; ++i) {
            buffer.append(":");
            Transport_carlight.packExtLightCapabilities(buffer, extLightCapabilitiesArray[i]);
        }
        buffer.append("}");
    }

    public static void packIntLightCapabilities(Buffer buffer, IntLightCapabilities intLightCapabilities) {
        if (intLightCapabilities == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carlight.IntLightCapabilities.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(intLightCapabilities.cabinLightStandard));
        buffer.append(":");
        buffer.append(Integer.toString(intLightCapabilities.cabinLightHighway));
        buffer.append(":");
        buffer.append(Integer.toString(intLightCapabilities.cabinLightCity));
        buffer.append(":");
        buffer.append(Integer.toString(intLightCapabilities.cabinLightCockpit));
        buffer.append(":");
        buffer.append(Integer.toString(intLightCapabilities.cabinLightFond));
        buffer.append(":");
        buffer.append(Integer.toString(intLightCapabilities.cabinLightAddOn1));
        buffer.append(":");
        buffer.append(Integer.toString(intLightCapabilities.cabinLightAddOn2));
        buffer.append(":");
        buffer.append(Integer.toString(intLightCapabilities.cabinLightOFF));
        buffer.append("}");
    }

    public static void packIntLightCapabilitiesArray(Buffer buffer, IntLightCapabilities[] intLightCapabilitiesArray) {
        if (intLightCapabilitiesArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.carlight.IntLightCapabilities.class.getName());
        buffer.append("[]");
        for (int i = 0; i < intLightCapabilitiesArray.length; ++i) {
            buffer.append(":");
            Transport_carlight.packIntLightCapabilities(buffer, intLightCapabilitiesArray[i]);
        }
        buffer.append("}");
    }

}

