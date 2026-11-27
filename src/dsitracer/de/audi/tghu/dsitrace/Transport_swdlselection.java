/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.swdlselection.ConfigInfo
 *  org.dsi.ifc.swdlselection.LameClient
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.TransportUtils;
import org.dsi.ifc.swdlselection.ConfigInfo;
import org.dsi.ifc.swdlselection.LameClient;

public final class Transport_swdlselection
extends TransportUtils {

    public static void packConfigInfo(Buffer buffer, ConfigInfo configInfo) {
        if (configInfo == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.swdlselection.ConfigInfo.class.getName());
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(configInfo.componentName));
        buffer.append(":");
        TransportUtils.packStringArray(buffer, configInfo.packets);
        buffer.append(":");
        TransportUtils.packStringArray(buffer, configInfo.configs);
        buffer.append("}");
    }

    public static void packConfigInfoArray(Buffer buffer, ConfigInfo[] configInfoArray) {
        if (configInfoArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.swdlselection.ConfigInfo.class.getName());
        buffer.append("[]");
        for (int i = 0; i < configInfoArray.length; ++i) {
            buffer.append(":");
            Transport_swdlselection.packConfigInfo(buffer, configInfoArray[i]);
        }
        buffer.append("}");
    }

    public static void packLameClient(Buffer buffer, LameClient lameClient) {
        if (lameClient == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.swdlselection.LameClient.class.getName());
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(lameClient.deviceId));
        buffer.append(":");
        buffer.append(Integer.toString(lameClient.mostId));
        buffer.append("}");
    }

    public static void packLameClientArray(Buffer buffer, LameClient[] lameClientArray) {
        if (lameClientArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.swdlselection.LameClient.class.getName());
        buffer.append("[]");
        for (int i = 0; i < lameClientArray.length; ++i) {
            buffer.append(":");
            Transport_swdlselection.packLameClient(buffer, lameClientArray[i]);
        }
        buffer.append("}");
    }

}

