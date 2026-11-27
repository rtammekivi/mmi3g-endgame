/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.displaymanagement.DisplayContext
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.TransportUtils;
import org.dsi.ifc.displaymanagement.DisplayContext;

public final class Transport_displaymanagement
extends TransportUtils {

    public static void packDisplayContext(Buffer buffer, DisplayContext displayContext) {
        if (displayContext == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.displaymanagement.DisplayContext.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(displayContext.id));
        buffer.append(":");
        TransportUtils.packIntArray(buffer, displayContext.displayableList);
        buffer.append("}");
    }

    public static void packDisplayContextArray(Buffer buffer, DisplayContext[] displayContextArray) {
        if (displayContextArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.displaymanagement.DisplayContext.class.getName());
        buffer.append("[]");
        for (int i = 0; i < displayContextArray.length; ++i) {
            buffer.append(":");
            Transport_displaymanagement.packDisplayContext(buffer, displayContextArray[i]);
        }
        buffer.append("}");
    }

}

