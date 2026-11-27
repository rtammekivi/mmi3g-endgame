/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.mostinfo.DeviceInfoData
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.TransportUtils;
import org.dsi.ifc.mostinfo.DeviceInfoData;

public final class Transport_mostinfo
extends TransportUtils {

    public static void packDeviceInfoData(Buffer buffer, DeviceInfoData deviceInfoData) {
        if (deviceInfoData == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.mostinfo.DeviceInfoData.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(deviceInfoData.sourceAddress));
        buffer.append(":");
        buffer.append(Short.toString(deviceInfoData.instID));
        buffer.append(":");
        buffer.append(Short.toString(deviceInfoData.deviceInfoID));
        buffer.append("}");
    }

    public static void packDeviceInfoDataArray(Buffer buffer, DeviceInfoData[] deviceInfoDataArray) {
        if (deviceInfoDataArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.mostinfo.DeviceInfoData.class.getName());
        buffer.append("[]");
        for (int i = 0; i < deviceInfoDataArray.length; ++i) {
            buffer.append(":");
            Transport_mostinfo.packDeviceInfoData(buffer, deviceInfoDataArray[i]);
        }
        buffer.append("}");
    }

}

