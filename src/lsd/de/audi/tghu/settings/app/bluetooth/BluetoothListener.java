/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.settings.app.bluetooth;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.commandlist.CommandListManager;
import org.dsi.ifc.bluetooth.DSIBluetoothListener;
import org.dsi.ifc.bluetooth.DiscoveredDevice;
import org.dsi.ifc.bluetooth.MasterRoleRequestStruct;
import org.dsi.ifc.bluetooth.PasskeyStateStruct;
import org.dsi.ifc.bluetooth.RequestIncomingService;
import org.dsi.ifc.bluetooth.ServiceRequestStateStruct;
import org.dsi.ifc.bluetooth.TranslateElement;
import org.dsi.ifc.bluetooth.TrustedDevice;

public class BluetoothListener
implements DSIBluetoothListener {
    private CommandListManager cmdListManager;
    private LogChannel logCh;

    public BluetoothListener(CommandListManager commandListManager, LogChannel logChannel) {
        this.cmdListManager = commandListManager;
        this.logCh = logChannel;
    }

    public void responseAbortConnectService(int n) {
        this.logCh.log(10000000, 721499);
        ((DSIBluetoothListener)this.cmdListManager.getCurrentDSIListener()).responseAbortConnectService(n);
    }

    public void responseAbortInquiry(int n) {
        this.logCh.log(10000000, 721500);
        ((DSIBluetoothListener)this.cmdListManager.getCurrentDSIListener()).responseAbortInquiry(n);
    }

    public void responseAcceptIncomingServiceRequest(int n) {
        this.logCh.log(10000000, 721501);
        ((DSIBluetoothListener)this.cmdListManager.getCurrentDSIListener()).responseAcceptIncomingServiceRequest(n);
    }

    public void responseConnectService(String string, String string2, int n, int n2) {
        this.logCh.log(10000000, 721502);
        ((DSIBluetoothListener)this.cmdListManager.getCurrentDSIListener()).responseConnectService(string, string2, n, n2);
    }

    public void responseDisconnectService(String string, int n, int n2) {
        this.logCh.log(10000000, 721503);
        ((DSIBluetoothListener)this.cmdListManager.getCurrentDSIListener()).responseDisconnectService(string, n, n2);
    }

    public void responseGetServices(String string, String string2, int[] nArray, int n) {
        this.logCh.log(10000000, 721504);
        ((DSIBluetoothListener)this.cmdListManager.getCurrentDSIListener()).responseGetServices(string, string2, nArray, n);
    }

    public void responseInquiry(int n, int n2) {
        this.logCh.log(10000000, 721505);
        ((DSIBluetoothListener)this.cmdListManager.getCurrentDSIListener()).responseInquiry(n, n2);
    }

    public void responsePasskeyResponse(String string, String string2, int n) {
        this.logCh.log(10000000, 721506, (Object)string, (Object)string2, (long)n);
        ((DSIBluetoothListener)this.cmdListManager.getCurrentDSIListener()).responsePasskeyResponse(string, string2, n);
    }

    public void responseReconnectAbort(int n) {
        this.logCh.log(10000000, 721507);
        ((DSIBluetoothListener)this.cmdListManager.getCurrentDSIListener()).responseReconnectAbort(n);
    }

    public void responseReconnectContinue(int n) {
        this.logCh.log(10000000, 721508);
        ((DSIBluetoothListener)this.cmdListManager.getCurrentDSIListener()).responseReconnectContinue(n);
    }

    public void responseRemoveAuthentication(String string, String string2, int n) {
        this.logCh.log(10000000, 721509);
        ((DSIBluetoothListener)this.cmdListManager.getCurrentDSIListener()).responseRemoveAuthentication(string, string2, n);
    }

    public void responseRestoreFactorySettings(int n) {
        this.logCh.log(10000000, 721510);
        ((DSIBluetoothListener)this.cmdListManager.getCurrentDSIListener()).responseRestoreFactorySettings(n);
    }

    public void responseSetCurrentSDPRecord(int n) {
        this.logCh.log(10000000, 721511);
        ((DSIBluetoothListener)this.cmdListManager.getCurrentDSIListener()).responseSetCurrentSDPRecord(n);
    }

    public void responseSwitchBTState(int n) {
        this.logCh.log(10000000, 721512);
        ((DSIBluetoothListener)this.cmdListManager.getCurrentDSIListener()).responseSwitchBTState(n);
    }

    public void updateAccessibleMode(int n, int n2) {
        if (n2 == 1) {
            this.logCh.log(10000000, 721513);
            ((DSIBluetoothListener)this.cmdListManager.getCurrentDSIListener()).updateAccessibleMode(n, n2);
        } else {
            this.logCh.log(100000, 721514, (long)n2);
        }
    }

    public void updateBTState(int n, int n2) {
        if (n2 == 1) {
            this.logCh.log(10000000, 721515);
            ((DSIBluetoothListener)this.cmdListManager.getCurrentDSIListener()).updateBTState(n, n2);
        } else {
            this.logCh.log(100000, 721516, (long)n2);
        }
    }

    public void updateCurrentSDPRecord(long l, int n) {
        if (n == 1) {
            this.logCh.log(10000000, 721517);
            ((DSIBluetoothListener)this.cmdListManager.getCurrentDSIListener()).updateCurrentSDPRecord(l, n);
        } else {
            this.logCh.log(100000, 721518, (long)n);
        }
    }

    public void updateDiscoveredDevices(DiscoveredDevice discoveredDevice, int n) {
        if (n == 1) {
            this.logCh.log(10000000, 721519);
            ((DSIBluetoothListener)this.cmdListManager.getCurrentDSIListener()).updateDiscoveredDevices(discoveredDevice, n);
        } else {
            this.logCh.log(100000, 721520, (long)n);
        }
    }

    public void updateIncomingServiceRequest(RequestIncomingService requestIncomingService, int n) {
        if (n == 1) {
            this.logCh.log(10000000, 721521);
            ((DSIBluetoothListener)this.cmdListManager.getCurrentDSIListener()).updateIncomingServiceRequest(requestIncomingService, n);
        } else {
            this.logCh.log(100000, 721522, (long)n);
        }
    }

    public void updatePasskeyState(PasskeyStateStruct passkeyStateStruct, int n) {
        if (n == 1) {
            this.logCh.log(10000000, 721523);
            ((DSIBluetoothListener)this.cmdListManager.getCurrentDSIListener()).updatePasskeyState(passkeyStateStruct, n);
        } else {
            this.logCh.log(100000, 721524, (long)n);
        }
    }

    public void updateReconnectIndicator(long l, int n) {
        if (n == 1) {
            this.logCh.log(10000000, 721525);
            ((DSIBluetoothListener)this.cmdListManager.getCurrentDSIListener()).updateReconnectIndicator(l, n);
        } else {
            this.logCh.log(100000, 721526, (long)n);
        }
    }

    public void updateServiceRequestState(ServiceRequestStateStruct serviceRequestStateStruct, int n) {
        if (n == 1) {
            this.logCh.log(10000000, 721527);
            ((DSIBluetoothListener)this.cmdListManager.getCurrentDSIListener()).updateServiceRequestState(serviceRequestStateStruct, n);
        } else {
            this.logCh.log(100000, 721528, (long)n);
        }
    }

    public void updateSupportedBTProfiles(long l, int n) {
        if (n == 1) {
            this.logCh.log(10000000, 721529);
            ((DSIBluetoothListener)this.cmdListManager.getCurrentDSIListener()).updateSupportedBTProfiles(l, n);
        } else {
            this.logCh.log(100000, 721530, (long)n);
        }
    }

    public void updateTranslate(TranslateElement[] translateElementArray, int n) {
        if (n == 1) {
            this.logCh.log(10000000, 721531);
            ((DSIBluetoothListener)this.cmdListManager.getCurrentDSIListener()).updateTranslate(translateElementArray, n);
        } else {
            this.logCh.log(100000, 721532, (long)n);
        }
    }

    public void updateTrustedDevices(TrustedDevice[] trustedDeviceArray, int n) {
        if (n == 1) {
            this.logCh.log(10000000, 721533);
            ((DSIBluetoothListener)this.cmdListManager.getCurrentDSIListener()).updateTrustedDevices(trustedDeviceArray, n);
        } else {
            this.logCh.log(100000, 721534, (long)n);
        }
    }

    public void updateUserFriendlyName(String string, int n) {
        if (n == 1) {
            this.logCh.log(10000000, 721535);
            ((DSIBluetoothListener)this.cmdListManager.getCurrentDSIListener()).updateUserFriendlyName(string, n);
        } else {
            this.logCh.log(100000, 721536, (long)n);
        }
    }

    public void asyncException(int n, String string, int n2) {
        this.logCh.log(10000, 721537, (Object)string, (long)n, (long)n2);
    }

    public void updateMasterRoleRequestError(MasterRoleRequestStruct masterRoleRequestStruct, int n) {
        if (n == 1) {
            this.logCh.log(10000000, 721538);
            ((DSIBluetoothListener)this.cmdListManager.getCurrentDSIListener()).updateMasterRoleRequestError(masterRoleRequestStruct, n);
        } else {
            this.logCh.log(100000, 721539, (long)n);
        }
    }
}

