/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.swdlprogress.DeviceOverviewProgress
 *  org.dsi.ifc.swdlprogress.GeneralProgress
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.TransportUtils;
import org.dsi.ifc.swdlprogress.DeviceOverviewProgress;
import org.dsi.ifc.swdlprogress.GeneralProgress;

public final class Transport_swdlprogress
extends TransportUtils {

    public static void packDeviceOverviewProgress(Buffer buffer, DeviceOverviewProgress deviceOverviewProgress) {
        if (deviceOverviewProgress == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.swdlprogress.DeviceOverviewProgress.class.getName());
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(deviceOverviewProgress.fileName));
        buffer.append(":");
        buffer.append(Byte.toString(deviceOverviewProgress.progress));
        buffer.append("}");
    }

    public static void packDeviceOverviewProgressArray(Buffer buffer, DeviceOverviewProgress[] deviceOverviewProgressArray) {
        if (deviceOverviewProgressArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.swdlprogress.DeviceOverviewProgress.class.getName());
        buffer.append("[]");
        for (int i = 0; i < deviceOverviewProgressArray.length; ++i) {
            buffer.append(":");
            Transport_swdlprogress.packDeviceOverviewProgress(buffer, deviceOverviewProgressArray[i]);
        }
        buffer.append("}");
    }

    public static void packGeneralProgress(Buffer buffer, GeneralProgress generalProgress) {
        if (generalProgress == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.swdlprogress.GeneralProgress.class.getName());
        buffer.append(":");
        buffer.append(Short.toString(generalProgress.currentStage));
        buffer.append(":");
        buffer.append(Short.toString(generalProgress.maxStage));
        buffer.append(":");
        buffer.append(Short.toString(generalProgress.finishedDevicesWithoutError));
        buffer.append(":");
        buffer.append(Short.toString(generalProgress.updatingDevices));
        buffer.append(":");
        buffer.append(Short.toString(generalProgress.unavailableDevices));
        buffer.append(":");
        buffer.append(Short.toString(generalProgress.finishedDevicesWithError));
        buffer.append(":");
        buffer.append(Short.toString(generalProgress.activeDevices));
        buffer.append("}");
    }

    public static void packGeneralProgressArray(Buffer buffer, GeneralProgress[] generalProgressArray) {
        if (generalProgressArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.swdlprogress.GeneralProgress.class.getName());
        buffer.append("[]");
        for (int i = 0; i < generalProgressArray.length; ++i) {
            buffer.append(":");
            Transport_swdlprogress.packGeneralProgress(buffer, generalProgressArray[i]);
        }
        buffer.append("}");
    }

}

