/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.iconrenderer.TextRenderingInfo
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.TransportUtils;
import org.dsi.ifc.iconrenderer.TextRenderingInfo;

public final class Transport_iconrenderer
extends TransportUtils {

    public static void packTextRenderingInfo(Buffer buffer, TextRenderingInfo textRenderingInfo) {
        if (textRenderingInfo == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.iconrenderer.TextRenderingInfo.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(textRenderingInfo.fontreference));
        buffer.append(":");
        buffer.append(Integer.toString(textRenderingInfo.fontSize));
        buffer.append(":");
        buffer.append(Integer.toString(textRenderingInfo.fontColor));
        buffer.append(":");
        buffer.append(Integer.toString(textRenderingInfo.deltaX));
        buffer.append(":");
        buffer.append(Integer.toString(textRenderingInfo.deltaY));
        buffer.append("}");
    }

    public static void packTextRenderingInfoArray(Buffer buffer, TextRenderingInfo[] textRenderingInfoArray) {
        if (textRenderingInfoArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.iconrenderer.TextRenderingInfo.class.getName());
        buffer.append("[]");
        for (int i = 0; i < textRenderingInfoArray.length; ++i) {
            buffer.append(":");
            Transport_iconrenderer.packTextRenderingInfo(buffer, textRenderingInfoArray[i]);
        }
        buffer.append("}");
    }

}

