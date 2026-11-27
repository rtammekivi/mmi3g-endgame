/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.datadisplay.CFrameStatus
 *  org.dsi.ifc.datadisplay.CVersion
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.TransportUtils;
import org.dsi.ifc.datadisplay.CFrameStatus;
import org.dsi.ifc.datadisplay.CVersion;

public final class Transport_datadisplay
extends TransportUtils {

    public static void packCFrameStatus(Buffer buffer, CFrameStatus cFrameStatus) {
        if (cFrameStatus == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.datadisplay.CFrameStatus.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(cFrameStatus.visibility));
        buffer.append(":");
        buffer.append(Integer.toString(cFrameStatus.reason));
        buffer.append("}");
    }

    public static void packCFrameStatusArray(Buffer buffer, CFrameStatus[] cFrameStatusArray) {
        if (cFrameStatusArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.datadisplay.CFrameStatus.class.getName());
        buffer.append("[]");
        for (int i = 0; i < cFrameStatusArray.length; ++i) {
            buffer.append(":");
            Transport_datadisplay.packCFrameStatus(buffer, cFrameStatusArray[i]);
        }
        buffer.append("}");
    }

    public static void packCVersion(Buffer buffer, CVersion cVersion) {
        if (cVersion == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.datadisplay.CVersion.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(cVersion.manufacturer));
        buffer.append(":");
        buffer.append(Byte.toString(cVersion.productionSWYear));
        buffer.append(":");
        buffer.append(Byte.toString(cVersion.productionSWCW));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(cVersion.projectDescription));
        buffer.append(":");
        buffer.append(Integer.toString(cVersion.country));
        buffer.append(":");
        buffer.append(Integer.toString(cVersion.variant));
        buffer.append(":");
        buffer.append(Integer.toString(cVersion.language));
        buffer.append(":");
        buffer.append(Byte.toString(cVersion.interfaceMinorVersion));
        buffer.append(":");
        buffer.append(Byte.toString(cVersion.interfaceMajorVersion));
        buffer.append(":");
        buffer.append(Byte.toString(cVersion.frameVersionNumber));
        buffer.append(":");
        buffer.append(Byte.toString(cVersion.bitmapVersionNumber));
        buffer.append(":");
        buffer.append(Integer.toString(cVersion.colorDepth));
        buffer.append("}");
    }

    public static void packCVersionArray(Buffer buffer, CVersion[] cVersionArray) {
        if (cVersionArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.datadisplay.CVersion.class.getName());
        buffer.append("[]");
        for (int i = 0; i < cVersionArray.length; ++i) {
            buffer.append(":");
            Transport_datadisplay.packCVersion(buffer, cVersionArray[i]);
        }
        buffer.append("}");
    }

}

