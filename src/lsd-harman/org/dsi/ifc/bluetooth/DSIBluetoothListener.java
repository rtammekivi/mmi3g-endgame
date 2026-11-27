/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.bluetooth;

import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.bluetooth.DiscoveredDevice;
import org.dsi.ifc.bluetooth.MasterRoleRequestStruct;
import org.dsi.ifc.bluetooth.PasskeyStateStruct;
import org.dsi.ifc.bluetooth.RequestIncomingService;
import org.dsi.ifc.bluetooth.ServiceRequestStateStruct;
import org.dsi.ifc.bluetooth.TranslateElement;
import org.dsi.ifc.bluetooth.TrustedDevice;

public interface DSIBluetoothListener
extends DSIListener {
    public void updateAccessibleMode(int var1, int var2);

    public void updateBTState(int var1, int var2);

    public void updateDiscoveredDevices(DiscoveredDevice var1, int var2);

    public void updateTranslate(TranslateElement[] var1, int var2);

    public void updateTrustedDevices(TrustedDevice[] var1, int var2);

    public void updatePasskeyState(PasskeyStateStruct var1, int var2);

    public void updateServiceRequestState(ServiceRequestStateStruct var1, int var2);

    public void updateUserFriendlyName(String var1, int var2);

    public void updateReconnectIndicator(long var1, int var3);

    public void updateIncomingServiceRequest(RequestIncomingService var1, int var2);

    public void updateSupportedBTProfiles(long var1, int var3);

    public void updateCurrentSDPRecord(long var1, int var3);

    public void updateMasterRoleRequestError(MasterRoleRequestStruct var1, int var2);

    public void responseConnectService(String var1, String var2, int var3, int var4);

    public void responseAbortConnectService(int var1);

    public void responseDisconnectService(String var1, int var2, int var3);

    public void responseGetServices(String var1, String var2, int[] var3, int var4);

    public void responseInquiry(int var1, int var2);

    public void responseAbortInquiry(int var1);

    public void responsePasskeyResponse(String var1, String var2, int var3);

    public void responseRemoveAuthentication(String var1, String var2, int var3);

    public void responseSwitchBTState(int var1);

    public void responseReconnectAbort(int var1);

    public void responseReconnectContinue(int var1);

    public void responseRestoreFactorySettings(int var1);

    public void responseAcceptIncomingServiceRequest(int var1);

    public void responseSetCurrentSDPRecord(int var1);
}

