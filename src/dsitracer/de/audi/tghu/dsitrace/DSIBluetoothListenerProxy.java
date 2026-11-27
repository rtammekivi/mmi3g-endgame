/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.base.DSIListener
 *  org.dsi.ifc.bluetooth.DSIBluetoothListener
 *  org.dsi.ifc.bluetooth.DiscoveredDevice
 *  org.dsi.ifc.bluetooth.MasterRoleRequestStruct
 *  org.dsi.ifc.bluetooth.PasskeyStateStruct
 *  org.dsi.ifc.bluetooth.RequestIncomingService
 *  org.dsi.ifc.bluetooth.ServiceRequestStateStruct
 *  org.dsi.ifc.bluetooth.TranslateElement
 *  org.dsi.ifc.bluetooth.TrustedDevice
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.AbstractListenerTraceProxy;
import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.ITraceRegistry;
import de.audi.tghu.dsitrace.TransportUtils;
import de.audi.tghu.dsitrace.Transport_bluetooth;
import java.util.Dictionary;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.bluetooth.DSIBluetoothListener;
import org.dsi.ifc.bluetooth.DiscoveredDevice;
import org.dsi.ifc.bluetooth.MasterRoleRequestStruct;
import org.dsi.ifc.bluetooth.PasskeyStateStruct;
import org.dsi.ifc.bluetooth.RequestIncomingService;
import org.dsi.ifc.bluetooth.ServiceRequestStateStruct;
import org.dsi.ifc.bluetooth.TranslateElement;
import org.dsi.ifc.bluetooth.TrustedDevice;

public final class DSIBluetoothListenerProxy
extends AbstractListenerTraceProxy
implements DSIBluetoothListener {

    public DSIBluetoothListenerProxy(ITraceRegistry iTraceRegistry, int n, Object object, Dictionary dictionary) {
        super(iTraceRegistry, n, object, dictionary);
        this.yySetTypeName(org.dsi.ifc.bluetooth.DSIBluetoothListener.class.getName());
    }

    public DSIBluetoothListenerProxy(ITraceRegistry iTraceRegistry, DSIListener dSIListener, int n) {
        super(iTraceRegistry, dSIListener, n);
        this.yySetTypeName(org.dsi.ifc.bluetooth.DSIBluetoothListener.class.getName());
    }

    public void updateAccessibleMode(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateAccessibleMode");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIBluetoothListener)this.yyDestService).updateAccessibleMode(n, n2);
    }

    public void updateBTState(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateBTState");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIBluetoothListener)this.yyDestService).updateBTState(n, n2);
    }

    public void updateDiscoveredDevices(DiscoveredDevice discoveredDevice, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateDiscoveredDevices");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_bluetooth.packDiscoveredDevice(buffer, discoveredDevice);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIBluetoothListener)this.yyDestService).updateDiscoveredDevices(discoveredDevice, n);
    }

    public void updateTranslate(TranslateElement[] translateElementArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateTranslate");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_bluetooth.packTranslateElementArray(buffer, translateElementArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIBluetoothListener)this.yyDestService).updateTranslate(translateElementArray, n);
    }

    public void updateTrustedDevices(TrustedDevice[] trustedDeviceArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateTrustedDevices");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_bluetooth.packTrustedDeviceArray(buffer, trustedDeviceArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIBluetoothListener)this.yyDestService).updateTrustedDevices(trustedDeviceArray, n);
    }

    public void updatePasskeyState(PasskeyStateStruct passkeyStateStruct, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updatePasskeyState");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_bluetooth.packPasskeyStateStruct(buffer, passkeyStateStruct);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIBluetoothListener)this.yyDestService).updatePasskeyState(passkeyStateStruct, n);
    }

    public void updateServiceRequestState(ServiceRequestStateStruct serviceRequestStateStruct, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateServiceRequestState");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_bluetooth.packServiceRequestStateStruct(buffer, serviceRequestStateStruct);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIBluetoothListener)this.yyDestService).updateServiceRequestState(serviceRequestStateStruct, n);
    }

    public void updateUserFriendlyName(String string, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateUserFriendlyName");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packString(buffer, string);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIBluetoothListener)this.yyDestService).updateUserFriendlyName(string, n);
    }

    public void updateReconnectIndicator(long l, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateReconnectIndicator");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIBluetoothListener)this.yyDestService).updateReconnectIndicator(l, n);
    }

    public void updateIncomingServiceRequest(RequestIncomingService requestIncomingService, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateIncomingServiceRequest");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_bluetooth.packRequestIncomingService(buffer, requestIncomingService);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIBluetoothListener)this.yyDestService).updateIncomingServiceRequest(requestIncomingService, n);
    }

    public void updateSupportedBTProfiles(long l, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateSupportedBTProfiles");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIBluetoothListener)this.yyDestService).updateSupportedBTProfiles(l, n);
    }

    public void updateCurrentSDPRecord(long l, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateCurrentSDPRecord");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIBluetoothListener)this.yyDestService).updateCurrentSDPRecord(l, n);
    }

    public void updateMasterRoleRequestError(MasterRoleRequestStruct masterRoleRequestStruct, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateMasterRoleRequestError");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_bluetooth.packMasterRoleRequestStruct(buffer, masterRoleRequestStruct);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIBluetoothListener)this.yyDestService).updateMasterRoleRequestError(masterRoleRequestStruct, n);
    }

    public void responseConnectService(String string, String string2, int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "responseConnectService");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packString(buffer, string);
                    buffer.append("|");
                    TransportUtils.packString(buffer, string2);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIBluetoothListener)this.yyDestService).responseConnectService(string, string2, n, n2);
    }

    public void responseAbortConnectService(int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "responseAbortConnectService");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIBluetoothListener)this.yyDestService).responseAbortConnectService(n);
    }

    public void responseDisconnectService(String string, int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "responseDisconnectService");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packString(buffer, string);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIBluetoothListener)this.yyDestService).responseDisconnectService(string, n, n2);
    }

    public void responseGetServices(String string, String string2, int[] nArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "responseGetServices");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packString(buffer, string);
                    buffer.append("|");
                    TransportUtils.packString(buffer, string2);
                    buffer.append("|");
                    TransportUtils.packIntArray(buffer, nArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIBluetoothListener)this.yyDestService).responseGetServices(string, string2, nArray, n);
    }

    public void responseInquiry(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "responseInquiry");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIBluetoothListener)this.yyDestService).responseInquiry(n, n2);
    }

    public void responseAbortInquiry(int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "responseAbortInquiry");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIBluetoothListener)this.yyDestService).responseAbortInquiry(n);
    }

    public void responsePasskeyResponse(String string, String string2, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "responsePasskeyResponse");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packString(buffer, string);
                    buffer.append("|");
                    TransportUtils.packString(buffer, string2);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIBluetoothListener)this.yyDestService).responsePasskeyResponse(string, string2, n);
    }

    public void responseRemoveAuthentication(String string, String string2, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "responseRemoveAuthentication");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packString(buffer, string);
                    buffer.append("|");
                    TransportUtils.packString(buffer, string2);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIBluetoothListener)this.yyDestService).responseRemoveAuthentication(string, string2, n);
    }

    public void responseSwitchBTState(int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "responseSwitchBTState");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIBluetoothListener)this.yyDestService).responseSwitchBTState(n);
    }

    public void responseReconnectAbort(int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "responseReconnectAbort");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIBluetoothListener)this.yyDestService).responseReconnectAbort(n);
    }

    public void responseReconnectContinue(int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "responseReconnectContinue");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIBluetoothListener)this.yyDestService).responseReconnectContinue(n);
    }

    public void responseRestoreFactorySettings(int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "responseRestoreFactorySettings");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIBluetoothListener)this.yyDestService).responseRestoreFactorySettings(n);
    }

    public void responseAcceptIncomingServiceRequest(int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "responseAcceptIncomingServiceRequest");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIBluetoothListener)this.yyDestService).responseAcceptIncomingServiceRequest(n);
    }

    public void responseSetCurrentSDPRecord(int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "responseSetCurrentSDPRecord");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIBluetoothListener)this.yyDestService).responseSetCurrentSDPRecord(n);
    }

}

