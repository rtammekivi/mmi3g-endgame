/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.tts.TTSInfo
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.TransportUtils;
import org.dsi.ifc.tts.TTSInfo;

public final class Transport_tts
extends TransportUtils {

    public static void packTTSInfo(Buffer buffer, TTSInfo tTSInfo) {
        if (tTSInfo == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.tts.TTSInfo.class.getName());
        buffer.append(":");
        buffer.append(Short.toString(tTSInfo.source));
        buffer.append(":");
        buffer.append(Integer.toString(tTSInfo.audioInfo));
        buffer.append("}");
    }

    public static void packTTSInfoArray(Buffer buffer, TTSInfo[] tTSInfoArray) {
        if (tTSInfoArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.tts.TTSInfo.class.getName());
        buffer.append("[]");
        for (int i = 0; i < tTSInfoArray.length; ++i) {
            buffer.append(":");
            Transport_tts.packTTSInfo(buffer, tTSInfoArray[i]);
        }
        buffer.append("}");
    }

}

