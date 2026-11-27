/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.keypanel.EncoderInfo
 *  org.dsi.ifc.keypanel.KeyInfo
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.TransportUtils;
import org.dsi.ifc.keypanel.EncoderInfo;
import org.dsi.ifc.keypanel.KeyInfo;

public final class Transport_keypanel
extends TransportUtils {

    public static void packEncoderInfo(Buffer buffer, EncoderInfo encoderInfo) {
        if (encoderInfo == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.keypanel.EncoderInfo.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(encoderInfo.keyboardID));
        buffer.append(":");
        buffer.append(Integer.toString(encoderInfo.keyIndex));
        buffer.append(":");
        buffer.append(Byte.toString(encoderInfo.incCounter));
        buffer.append("}");
    }

    public static void packEncoderInfoArray(Buffer buffer, EncoderInfo[] encoderInfoArray) {
        if (encoderInfoArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.keypanel.EncoderInfo.class.getName());
        buffer.append("[]");
        for (int i = 0; i < encoderInfoArray.length; ++i) {
            buffer.append(":");
            Transport_keypanel.packEncoderInfo(buffer, encoderInfoArray[i]);
        }
        buffer.append("}");
    }

    public static void packKeyInfo(Buffer buffer, KeyInfo keyInfo) {
        if (keyInfo == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.keypanel.KeyInfo.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(keyInfo.keyboardID));
        buffer.append(":");
        buffer.append(Integer.toString(keyInfo.keyEvent));
        buffer.append(":");
        buffer.append(Integer.toString(keyInfo.keyEventType));
        buffer.append("}");
    }

    public static void packKeyInfoArray(Buffer buffer, KeyInfo[] keyInfoArray) {
        if (keyInfoArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.keypanel.KeyInfo.class.getName());
        buffer.append("[]");
        for (int i = 0; i < keyInfoArray.length; ++i) {
            buffer.append(":");
            Transport_keypanel.packKeyInfo(buffer, keyInfoArray[i]);
        }
        buffer.append("}");
    }

}

