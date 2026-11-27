/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.cardriverassistance.ACCCapabilities
 *  org.dsi.ifc.cardriverassistance.AWVCapabilities
 *  org.dsi.ifc.cardriverassistance.LDWCapabilities
 *  org.dsi.ifc.cardriverassistance.SWACapabilities
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.TransportUtils;
import org.dsi.ifc.cardriverassistance.ACCCapabilities;
import org.dsi.ifc.cardriverassistance.AWVCapabilities;
import org.dsi.ifc.cardriverassistance.LDWCapabilities;
import org.dsi.ifc.cardriverassistance.SWACapabilities;

public final class Transport_cardriverassistance
extends TransportUtils {

    public static void packACCCapabilities(Buffer buffer, ACCCapabilities aCCCapabilities) {
        if (aCCCapabilities == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.cardriverassistance.ACCCapabilities.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(aCCCapabilities.gongVolume));
        buffer.append(":");
        buffer.append(Integer.toString(aCCCapabilities.timegap));
        buffer.append(":");
        buffer.append(Integer.toString(aCCCapabilities.drivingProgram));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(aCCCapabilities.engineFlag));
        buffer.append("}");
    }

    public static void packACCCapabilitiesArray(Buffer buffer, ACCCapabilities[] aCCCapabilitiesArray) {
        if (aCCCapabilitiesArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.cardriverassistance.ACCCapabilities.class.getName());
        buffer.append("[]");
        for (int i = 0; i < aCCCapabilitiesArray.length; ++i) {
            buffer.append(":");
            Transport_cardriverassistance.packACCCapabilities(buffer, aCCCapabilitiesArray[i]);
        }
        buffer.append("}");
    }

    public static void packAWVCapabilities(Buffer buffer, AWVCapabilities aWVCapabilities) {
        if (aWVCapabilities == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.cardriverassistance.AWVCapabilities.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(aWVCapabilities.system));
        buffer.append(":");
        buffer.append(Integer.toString(aWVCapabilities.warning));
        buffer.append("}");
    }

    public static void packAWVCapabilitiesArray(Buffer buffer, AWVCapabilities[] aWVCapabilitiesArray) {
        if (aWVCapabilitiesArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.cardriverassistance.AWVCapabilities.class.getName());
        buffer.append("[]");
        for (int i = 0; i < aWVCapabilitiesArray.length; ++i) {
            buffer.append(":");
            Transport_cardriverassistance.packAWVCapabilities(buffer, aWVCapabilitiesArray[i]);
        }
        buffer.append("}");
    }

    public static void packLDWCapabilities(Buffer buffer, LDWCapabilities lDWCapabilities) {
        if (lDWCapabilities == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.cardriverassistance.LDWCapabilities.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(lDWCapabilities.system));
        buffer.append(":");
        buffer.append(Integer.toString(lDWCapabilities.warningTime));
        buffer.append(":");
        buffer.append(Integer.toString(lDWCapabilities.steeringWheelVibration));
        buffer.append("}");
    }

    public static void packLDWCapabilitiesArray(Buffer buffer, LDWCapabilities[] lDWCapabilitiesArray) {
        if (lDWCapabilitiesArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.cardriverassistance.LDWCapabilities.class.getName());
        buffer.append("[]");
        for (int i = 0; i < lDWCapabilitiesArray.length; ++i) {
            buffer.append(":");
            Transport_cardriverassistance.packLDWCapabilities(buffer, lDWCapabilitiesArray[i]);
        }
        buffer.append("}");
    }

    public static void packSWACapabilities(Buffer buffer, SWACapabilities sWACapabilities) {
        if (sWACapabilities == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.cardriverassistance.SWACapabilities.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(sWACapabilities.brightness));
        buffer.append(":");
        buffer.append(Integer.toString(sWACapabilities.warningtime));
        buffer.append(":");
        buffer.append(Integer.toString(sWACapabilities.frequence));
        buffer.append(":");
        buffer.append(Integer.toString(sWACapabilities.system));
        buffer.append("}");
    }

    public static void packSWACapabilitiesArray(Buffer buffer, SWACapabilities[] sWACapabilitiesArray) {
        if (sWACapabilitiesArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.cardriverassistance.SWACapabilities.class.getName());
        buffer.append("[]");
        for (int i = 0; i < sWACapabilitiesArray.length; ++i) {
            buffer.append(":");
            Transport_cardriverassistance.packSWACapabilities(buffer, sWACapabilitiesArray[i]);
        }
        buffer.append("}");
    }

}

