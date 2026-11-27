/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.settings.app.bluetooth.commands;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.commandlist.Command;
import de.audi.tghu.settings.app.ModelAccess;
import de.audi.tghu.settings.app.SettingsModelBank;
import de.audi.tghu.settings.app.bluetooth.BluetoothApplication;
import org.dsi.ifc.bluetooth.DSIBluetoothListener;
import org.dsi.ifc.bluetooth.DiscoveredDevice;
import org.dsi.ifc.bluetooth.MasterRoleRequestStruct;
import org.dsi.ifc.bluetooth.PasskeyStateStruct;
import org.dsi.ifc.bluetooth.RequestIncomingService;
import org.dsi.ifc.bluetooth.ServiceRequestStateStruct;
import org.dsi.ifc.bluetooth.TranslateElement;
import org.dsi.ifc.bluetooth.TrustedDevice;

public abstract class BluetoothCommand
extends Command
implements DSIBluetoothListener {
    protected BluetoothApplication btApp;
    protected DSIBluetoothListener defaultListener;

    public BluetoothCommand(BluetoothApplication bluetoothApplication, LogChannel logChannel) {
        super(logChannel);
        this.btApp = bluetoothApplication;
        this.defaultListener = (DSIBluetoothListener)this.btApp.getCmdListManager().getDefaultHandler();
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        settingsModelBank.btConnectionErrorChoice.setValue(-1);
    }

    public abstract String toString();

    public void updateMasterRoleRequestError(MasterRoleRequestStruct masterRoleRequestStruct, int n) {
        this.defaultListener.updateMasterRoleRequestError(masterRoleRequestStruct, n);
    }

    public void responseAbortConnectService(int n) {
        this.defaultListener.responseAbortConnectService(n);
    }

    public void responseAbortInquiry(int n) {
        this.defaultListener.responseAbortInquiry(n);
    }

    public void responseAcceptIncomingServiceRequest(int n) {
        this.defaultListener.responseAcceptIncomingServiceRequest(n);
    }

    public void responseConnectService(String string, String string2, int n, int n2) {
        this.defaultListener.responseConnectService(string, string2, n, n2);
    }

    public void responseDisconnectService(String string, int n, int n2) {
        this.defaultListener.responseDisconnectService(string, n, n2);
    }

    public void responseGetServices(String string, String string2, int[] nArray, int n) {
        this.defaultListener.responseGetServices(string, string2, nArray, n);
    }

    public void responseInquiry(int n, int n2) {
        this.defaultListener.responseInquiry(n, n2);
    }

    public void responsePasskeyResponse(String string, String string2, int n) {
        this.defaultListener.responsePasskeyResponse(string, string2, n);
    }

    public void responseReconnectAbort(int n) {
        this.defaultListener.responseReconnectAbort(n);
    }

    public void responseReconnectContinue(int n) {
        this.defaultListener.responseReconnectContinue(n);
    }

    public void responseRemoveAuthentication(String string, String string2, int n) {
        this.defaultListener.responseRemoveAuthentication(string, string2, n);
    }

    public void responseRestoreFactorySettings(int n) {
        this.defaultListener.responseRestoreFactorySettings(n);
    }

    public void responseSetCurrentSDPRecord(int n) {
        this.defaultListener.responseSetCurrentSDPRecord(n);
    }

    public void responseSwitchBTState(int n) {
        this.defaultListener.responseSwitchBTState(n);
    }

    public void updateAccessibleMode(int n, int n2) {
        this.defaultListener.updateAccessibleMode(n, n2);
    }

    public void updateBTState(int n, int n2) {
        this.defaultListener.updateBTState(n, n2);
    }

    public void updateCurrentSDPRecord(long l, int n) {
        this.defaultListener.updateCurrentSDPRecord(l, n);
    }

    public void updateDiscoveredDevices(DiscoveredDevice discoveredDevice, int n) {
        this.defaultListener.updateDiscoveredDevices(discoveredDevice, n);
    }

    public void updateIncomingServiceRequest(RequestIncomingService requestIncomingService, int n) {
        this.defaultListener.updateIncomingServiceRequest(requestIncomingService, n);
    }

    public void updatePasskeyState(PasskeyStateStruct passkeyStateStruct, int n) {
        this.defaultListener.updatePasskeyState(passkeyStateStruct, n);
    }

    public void updateReconnectIndicator(long l, int n) {
        this.defaultListener.updateReconnectIndicator(l, n);
    }

    public void updateServiceRequestState(ServiceRequestStateStruct serviceRequestStateStruct, int n) {
        this.defaultListener.updateServiceRequestState(serviceRequestStateStruct, n);
    }

    public void updateSupportedBTProfiles(long l, int n) {
        this.defaultListener.updateSupportedBTProfiles(l, n);
    }

    public void updateTranslate(TranslateElement[] translateElementArray, int n) {
        this.defaultListener.updateTranslate(translateElementArray, n);
    }

    public void updateTrustedDevices(TrustedDevice[] trustedDeviceArray, int n) {
        this.defaultListener.updateTrustedDevices(trustedDeviceArray, n);
    }

    public void updateUserFriendlyName(String string, int n) {
        this.defaultListener.updateUserFriendlyName(string, n);
    }
}

