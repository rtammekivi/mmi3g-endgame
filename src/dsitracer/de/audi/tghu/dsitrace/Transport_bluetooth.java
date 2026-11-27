/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.bluetooth.DiscoveredDevice
 *  org.dsi.ifc.bluetooth.MasterRoleRequestStruct
 *  org.dsi.ifc.bluetooth.PasskeyStateStruct
 *  org.dsi.ifc.bluetooth.RequestIncomingService
 *  org.dsi.ifc.bluetooth.ServiceRequestStateStruct
 *  org.dsi.ifc.bluetooth.TranslateElement
 *  org.dsi.ifc.bluetooth.TrustedDevice
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.TransportUtils;
import org.dsi.ifc.bluetooth.DiscoveredDevice;
import org.dsi.ifc.bluetooth.MasterRoleRequestStruct;
import org.dsi.ifc.bluetooth.PasskeyStateStruct;
import org.dsi.ifc.bluetooth.RequestIncomingService;
import org.dsi.ifc.bluetooth.ServiceRequestStateStruct;
import org.dsi.ifc.bluetooth.TranslateElement;
import org.dsi.ifc.bluetooth.TrustedDevice;

public final class Transport_bluetooth
extends TransportUtils {

    public static void packDiscoveredDevice(Buffer buffer, DiscoveredDevice discoveredDevice) {
        if (discoveredDevice == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.bluetooth.DiscoveredDevice.class.getName());
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(discoveredDevice.deviceName));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(discoveredDevice.deviceAddress));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(discoveredDevice.deviceClass));
        buffer.append(":");
        TransportUtils.packIntArray(buffer, discoveredDevice.ServiceList);
        buffer.append("}");
    }

    public static void packDiscoveredDeviceArray(Buffer buffer, DiscoveredDevice[] discoveredDeviceArray) {
        if (discoveredDeviceArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.bluetooth.DiscoveredDevice.class.getName());
        buffer.append("[]");
        for (int i = 0; i < discoveredDeviceArray.length; ++i) {
            buffer.append(":");
            Transport_bluetooth.packDiscoveredDevice(buffer, discoveredDeviceArray[i]);
        }
        buffer.append("}");
    }

    public static void packMasterRoleRequestStruct(Buffer buffer, MasterRoleRequestStruct masterRoleRequestStruct) {
        if (masterRoleRequestStruct == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.bluetooth.MasterRoleRequestStruct.class.getName());
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(masterRoleRequestStruct.DeviceAddress));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(masterRoleRequestStruct.DeviceName));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(masterRoleRequestStruct.Requested));
        buffer.append("}");
    }

    public static void packMasterRoleRequestStructArray(Buffer buffer, MasterRoleRequestStruct[] masterRoleRequestStructArray) {
        if (masterRoleRequestStructArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.bluetooth.MasterRoleRequestStruct.class.getName());
        buffer.append("[]");
        for (int i = 0; i < masterRoleRequestStructArray.length; ++i) {
            buffer.append(":");
            Transport_bluetooth.packMasterRoleRequestStruct(buffer, masterRoleRequestStructArray[i]);
        }
        buffer.append("}");
    }

    public static void packPasskeyStateStruct(Buffer buffer, PasskeyStateStruct passkeyStateStruct) {
        if (passkeyStateStruct == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.bluetooth.PasskeyStateStruct.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(passkeyStateStruct.btPasskeyState));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(passkeyStateStruct.btDeviceAddress));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(passkeyStateStruct.btDeviceName));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(passkeyStateStruct.btPasskey));
        buffer.append("}");
    }

    public static void packPasskeyStateStructArray(Buffer buffer, PasskeyStateStruct[] passkeyStateStructArray) {
        if (passkeyStateStructArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.bluetooth.PasskeyStateStruct.class.getName());
        buffer.append("[]");
        for (int i = 0; i < passkeyStateStructArray.length; ++i) {
            buffer.append(":");
            Transport_bluetooth.packPasskeyStateStruct(buffer, passkeyStateStructArray[i]);
        }
        buffer.append("}");
    }

    public static void packRequestIncomingService(Buffer buffer, RequestIncomingService requestIncomingService) {
        if (requestIncomingService == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.bluetooth.RequestIncomingService.class.getName());
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(requestIncomingService.btDeviceName));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(requestIncomingService.btDeviceAddress));
        buffer.append(":");
        buffer.append(Integer.toString(requestIncomingService.btServiceType));
        buffer.append("}");
    }

    public static void packRequestIncomingServiceArray(Buffer buffer, RequestIncomingService[] requestIncomingServiceArray) {
        if (requestIncomingServiceArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.bluetooth.RequestIncomingService.class.getName());
        buffer.append("[]");
        for (int i = 0; i < requestIncomingServiceArray.length; ++i) {
            buffer.append(":");
            Transport_bluetooth.packRequestIncomingService(buffer, requestIncomingServiceArray[i]);
        }
        buffer.append("}");
    }

    public static void packServiceRequestStateStruct(Buffer buffer, ServiceRequestStateStruct serviceRequestStateStruct) {
        if (serviceRequestStateStruct == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.bluetooth.ServiceRequestStateStruct.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(serviceRequestStateStruct.btServiceRequestState));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(serviceRequestStateStruct.beDeviceAddress));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(serviceRequestStateStruct.btDeviceName));
        buffer.append("}");
    }

    public static void packServiceRequestStateStructArray(Buffer buffer, ServiceRequestStateStruct[] serviceRequestStateStructArray) {
        if (serviceRequestStateStructArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.bluetooth.ServiceRequestStateStruct.class.getName());
        buffer.append("[]");
        for (int i = 0; i < serviceRequestStateStructArray.length; ++i) {
            buffer.append(":");
            Transport_bluetooth.packServiceRequestStateStruct(buffer, serviceRequestStateStructArray[i]);
        }
        buffer.append("}");
    }

    public static void packTranslateElement(Buffer buffer, TranslateElement translateElement) {
        if (translateElement == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.bluetooth.TranslateElement.class.getName());
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(translateElement.deviceAddress));
        buffer.append(":");
        buffer.append(Integer.toString(translateElement.serviceType));
        buffer.append(":");
        buffer.append(Integer.toString(translateElement.serviceActive));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(translateElement.interfaceClassName));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(translateElement.roleName));
        buffer.append("}");
    }

    public static void packTranslateElementArray(Buffer buffer, TranslateElement[] translateElementArray) {
        if (translateElementArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.bluetooth.TranslateElement.class.getName());
        buffer.append("[]");
        for (int i = 0; i < translateElementArray.length; ++i) {
            buffer.append(":");
            Transport_bluetooth.packTranslateElement(buffer, translateElementArray[i]);
        }
        buffer.append("}");
    }

    public static void packTrustedDevice(Buffer buffer, TrustedDevice trustedDevice) {
        if (trustedDevice == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.bluetooth.TrustedDevice.class.getName());
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(trustedDevice.deviceName));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(trustedDevice.deviceAddress));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(trustedDevice.deviceClass));
        buffer.append(":");
        buffer.append(Integer.toString(trustedDevice.deviceSecurity));
        buffer.append(":");
        buffer.append(Integer.toString(trustedDevice.deviceConnection));
        buffer.append(":");
        buffer.append(Integer.toString(trustedDevice.linkMode));
        buffer.append("}");
    }

    public static void packTrustedDeviceArray(Buffer buffer, TrustedDevice[] trustedDeviceArray) {
        if (trustedDeviceArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.bluetooth.TrustedDevice.class.getName());
        buffer.append("[]");
        for (int i = 0; i < trustedDeviceArray.length; ++i) {
            buffer.append(":");
            Transport_bluetooth.packTrustedDevice(buffer, trustedDeviceArray[i]);
        }
        buffer.append("}");
    }

}

