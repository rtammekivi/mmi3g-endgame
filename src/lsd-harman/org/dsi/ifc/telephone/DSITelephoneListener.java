/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.telephone;

import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.telephone.ActivationStateStruct;
import org.dsi.ifc.telephone.CFData2;
import org.dsi.ifc.telephone.CWResult;
import org.dsi.ifc.telephone.CallDuration;
import org.dsi.ifc.telephone.CallInformation;
import org.dsi.ifc.telephone.FACData2;
import org.dsi.ifc.telephone.LockStateStruct;
import org.dsi.ifc.telephone.NADTemperatureStruct;
import org.dsi.ifc.telephone.NetworkIdentifiers;
import org.dsi.ifc.telephone.NetworkProvider;
import org.dsi.ifc.telephone.NetworkProviderName;
import org.dsi.ifc.telephone.RegisterStateStruct;
import org.dsi.ifc.telephone.ServiceCodeTypeStruct;
import org.dsi.ifc.telephone.SuppServiceResponseStruct;

public interface DSITelephoneListener
extends DSIListener {
    public void updateActivationState(ActivationStateStruct var1, int var2);

    public void updateNADState(int var1, int var2);

    public void updateNADTemperature(NADTemperatureStruct var1, int var2);

    public void updateLockState(LockStateStruct var1, int var2);

    public void updateSignalQuality(int var1, int var2);

    public void updateRegisterState(RegisterStateStruct var1, int var2);

    public void updateNetworkProvider(NetworkProviderName var1, int var2);

    public void updateNetworkType(int var1, int var2);

    public void updateNetworkIdentifiers(NetworkIdentifiers var1, int var2);

    public void updateCallList(CallInformation[] var1, int var2);

    public void updateCallDurationList(CallDuration[] var1, int var2);

    public void updateDisconnectReason(int var1, int var2);

    public void updateHandsFreeMode(int var1, int var2);

    public void updateMICMuteState(int var1, int var2);

    public void updatePowerDownDelay(int var1, int var2);

    public void updateSuppServiceResponse(SuppServiceResponseStruct var1, int var2);

    public void updateServiceCodeType(ServiceCodeTypeStruct var1, int var2);

    public void updateCradlePlugInState(int var1, int var2);

    public void updateConferenceCallID(int var1, int var2);

    public void updateTelEmerNumsAttr(String[] var1, int var2);

    public void updateCDMAThreeWayCallingSetting(boolean var1, int var2);

    public void responseNetworkRegistration(int var1);

    public void responseNetworkSearch(NetworkProvider[] var1, int var2);

    public void responseAbortNetworkRegistration(int var1);

    public void responseAbortNetworkSearch(int var1);

    public void responseDialNumber(int var1, SuppServiceResponseStruct var2);

    public void responseAcceptCall(int var1);

    public void responseHangupCall(int var1);

    public void responseSwapCalls(int var1);

    public void responseJoinCalls(int var1);

    public void responseSplitCall(int var1);

    public void responsePhoneEnable(int var1);

    public void responseChangeCode(int var1, int var2);

    public void responseRestoreFactorySettings(int var1);

    public void responseCallWaiting(CWResult[] var1, int var2);

    public void responseCallForward(CFData2[] var1, int var2);

    public void responseFacilityLock(FACData2[] var1, int var2);

    public void responseCLIR(int var1, int var2, int var3);

    public void responseTelPower(int var1);

    public void responseServiceCodeAbort(int var1);

    public void responseEmergencyNumbers(String[] var1, int var2);
}

