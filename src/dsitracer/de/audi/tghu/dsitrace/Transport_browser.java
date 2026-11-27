/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.browser.Medium
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.TransportUtils;
import org.dsi.ifc.browser.Medium;

public final class Transport_browser
extends TransportUtils {

    public static void packMedium(Buffer buffer, Medium medium) {
        if (medium == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.browser.Medium.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(medium.id));
        buffer.append(":");
        buffer.append(Integer.toString(medium.mediumType));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(medium.name));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(medium.updateMedium));
        buffer.append(":");
        buffer.append(Integer.toString(medium.mediumState));
        buffer.append("}");
    }

    public static void packMediumArray(Buffer buffer, Medium[] mediumArray) {
        if (mediumArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.browser.Medium.class.getName());
        buffer.append("[]");
        for (int i = 0; i < mediumArray.length; ++i) {
            buffer.append(":");
            Transport_browser.packMedium(buffer, mediumArray[i]);
        }
        buffer.append("}");
    }

}

