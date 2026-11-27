/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.diaghmiattribs.UnitTypes
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.TransportUtils;
import org.dsi.ifc.diaghmiattribs.UnitTypes;

public final class Transport_diaghmiattribs
extends TransportUtils {

    public static void packUnitTypes(Buffer buffer, UnitTypes unitTypes) {
        if (unitTypes == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.diaghmiattribs.UnitTypes.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(unitTypes.temperatureUnit));
        buffer.append(":");
        buffer.append(Integer.toString(unitTypes.distanceSpeedUnit));
        buffer.append(":");
        buffer.append(Integer.toString(unitTypes.pressureUnit));
        buffer.append(":");
        buffer.append(Integer.toString(unitTypes.volumeUnit));
        buffer.append(":");
        buffer.append(Integer.toString(unitTypes.clockFormat));
        buffer.append(":");
        buffer.append(Integer.toString(unitTypes.dateFormat));
        buffer.append(":");
        buffer.append(Integer.toString(unitTypes.consumptionUnit));
        buffer.append("}");
    }

    public static void packUnitTypesArray(Buffer buffer, UnitTypes[] unitTypesArray) {
        if (unitTypesArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.diaghmiattribs.UnitTypes.class.getName());
        buffer.append("[]");
        for (int i = 0; i < unitTypesArray.length; ++i) {
            buffer.append(":");
            Transport_diaghmiattribs.packUnitTypes(buffer, unitTypesArray[i]);
        }
        buffer.append("}");
    }

}

