/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.base.DSIListener
 *  org.dsi.ifc.telephone.ActivationStateStruct
 *  org.dsi.ifc.telephone.CFData2
 *  org.dsi.ifc.telephone.CWResult
 *  org.dsi.ifc.telephone.CallDuration
 *  org.dsi.ifc.telephone.CallInformation
 *  org.dsi.ifc.telephone.DSITelephoneListener
 *  org.dsi.ifc.telephone.FACData2
 *  org.dsi.ifc.telephone.LockStateStruct
 *  org.dsi.ifc.telephone.NADTemperatureStruct
 *  org.dsi.ifc.telephone.NetworkIdentifiers
 *  org.dsi.ifc.telephone.NetworkProvider
 *  org.dsi.ifc.telephone.NetworkProviderName
 *  org.dsi.ifc.telephone.RegisterStateStruct
 *  org.dsi.ifc.telephone.ServiceCodeTypeStruct
 *  org.dsi.ifc.telephone.SuppServiceResponseStruct
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.AbstractListenerTraceProxy;
import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.ITraceRegistry;
import de.audi.tghu.dsitrace.TransportUtils;
import de.audi.tghu.dsitrace.Transport_telephone;
import java.util.Dictionary;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.telephone.ActivationStateStruct;
import org.dsi.ifc.telephone.CFData2;
import org.dsi.ifc.telephone.CWResult;
import org.dsi.ifc.telephone.CallDuration;
import org.dsi.ifc.telephone.CallInformation;
import org.dsi.ifc.telephone.DSITelephoneListener;
import org.dsi.ifc.telephone.FACData2;
import org.dsi.ifc.telephone.LockStateStruct;
import org.dsi.ifc.telephone.NADTemperatureStruct;
import org.dsi.ifc.telephone.NetworkIdentifiers;
import org.dsi.ifc.telephone.NetworkProvider;
import org.dsi.ifc.telephone.NetworkProviderName;
import org.dsi.ifc.telephone.RegisterStateStruct;
import org.dsi.ifc.telephone.ServiceCodeTypeStruct;
import org.dsi.ifc.telephone.SuppServiceResponseStruct;

public final class DSITelephoneListenerProxy
extends AbstractListenerTraceProxy
implements DSITelephoneListener {

    public DSITelephoneListenerProxy(ITraceRegistry iTraceRegistry, int n, Object object, Dictionary dictionary) {
        super(iTraceRegistry, n, object, dictionary);
        this.yySetTypeName(org.dsi.ifc.telephone.DSITelephoneListener.class.getName());
    }

    public DSITelephoneListenerProxy(ITraceRegistry iTraceRegistry, DSIListener dSIListener, int n) {
        super(iTraceRegistry, dSIListener, n);
        this.yySetTypeName(org.dsi.ifc.telephone.DSITelephoneListener.class.getName());
    }

    public void updateActivationState(ActivationStateStruct activationStateStruct, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateActivationState");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_telephone.packActivationStateStruct(buffer, activationStateStruct);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSITelephoneListener)this.yyDestService).updateActivationState(activationStateStruct, n);
    }

    public void updateNADState(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateNADState");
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
        ((DSITelephoneListener)this.yyDestService).updateNADState(n, n2);
    }

    public void updateNADTemperature(NADTemperatureStruct nADTemperatureStruct, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateNADTemperature");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_telephone.packNADTemperatureStruct(buffer, nADTemperatureStruct);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSITelephoneListener)this.yyDestService).updateNADTemperature(nADTemperatureStruct, n);
    }

    public void updateLockState(LockStateStruct lockStateStruct, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateLockState");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_telephone.packLockStateStruct(buffer, lockStateStruct);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSITelephoneListener)this.yyDestService).updateLockState(lockStateStruct, n);
    }

    public void updateSignalQuality(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateSignalQuality");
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
        ((DSITelephoneListener)this.yyDestService).updateSignalQuality(n, n2);
    }

    public void updateRegisterState(RegisterStateStruct registerStateStruct, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateRegisterState");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_telephone.packRegisterStateStruct(buffer, registerStateStruct);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSITelephoneListener)this.yyDestService).updateRegisterState(registerStateStruct, n);
    }

    public void updateNetworkProvider(NetworkProviderName networkProviderName, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateNetworkProvider");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_telephone.packNetworkProviderName(buffer, networkProviderName);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSITelephoneListener)this.yyDestService).updateNetworkProvider(networkProviderName, n);
    }

    public void updateNetworkType(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateNetworkType");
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
        ((DSITelephoneListener)this.yyDestService).updateNetworkType(n, n2);
    }

    public void updateNetworkIdentifiers(NetworkIdentifiers networkIdentifiers, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateNetworkIdentifiers");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_telephone.packNetworkIdentifiers(buffer, networkIdentifiers);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSITelephoneListener)this.yyDestService).updateNetworkIdentifiers(networkIdentifiers, n);
    }

    public void updateCallList(CallInformation[] callInformationArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateCallList");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_telephone.packCallInformationArray(buffer, callInformationArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSITelephoneListener)this.yyDestService).updateCallList(callInformationArray, n);
    }

    public void updateCallDurationList(CallDuration[] callDurationArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateCallDurationList");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_telephone.packCallDurationArray(buffer, callDurationArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSITelephoneListener)this.yyDestService).updateCallDurationList(callDurationArray, n);
    }

    public void updateDisconnectReason(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateDisconnectReason");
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
        ((DSITelephoneListener)this.yyDestService).updateDisconnectReason(n, n2);
    }

    public void updateHandsFreeMode(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateHandsFreeMode");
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
        ((DSITelephoneListener)this.yyDestService).updateHandsFreeMode(n, n2);
    }

    public void updateMICMuteState(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateMICMuteState");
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
        ((DSITelephoneListener)this.yyDestService).updateMICMuteState(n, n2);
    }

    public void updatePowerDownDelay(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updatePowerDownDelay");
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
        ((DSITelephoneListener)this.yyDestService).updatePowerDownDelay(n, n2);
    }

    public void updateSuppServiceResponse(SuppServiceResponseStruct suppServiceResponseStruct, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateSuppServiceResponse");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_telephone.packSuppServiceResponseStruct(buffer, suppServiceResponseStruct);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSITelephoneListener)this.yyDestService).updateSuppServiceResponse(suppServiceResponseStruct, n);
    }

    public void updateServiceCodeType(ServiceCodeTypeStruct serviceCodeTypeStruct, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateServiceCodeType");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_telephone.packServiceCodeTypeStruct(buffer, serviceCodeTypeStruct);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSITelephoneListener)this.yyDestService).updateServiceCodeType(serviceCodeTypeStruct, n);
    }

    public void updateCradlePlugInState(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateCradlePlugInState");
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
        ((DSITelephoneListener)this.yyDestService).updateCradlePlugInState(n, n2);
    }

    public void updateConferenceCallID(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateConferenceCallID");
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
        ((DSITelephoneListener)this.yyDestService).updateConferenceCallID(n, n2);
    }

    public void updateTelEmerNumsAttr(String[] stringArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateTelEmerNumsAttr");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packStringArray(buffer, stringArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSITelephoneListener)this.yyDestService).updateTelEmerNumsAttr(stringArray, n);
    }

    public void updateCDMAThreeWayCallingSetting(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateCDMAThreeWayCallingSetting");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSITelephoneListener)this.yyDestService).updateCDMAThreeWayCallingSetting(bl, n);
    }

    public void responseNetworkRegistration(int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "responseNetworkRegistration");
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
        ((DSITelephoneListener)this.yyDestService).responseNetworkRegistration(n);
    }

    public void responseNetworkSearch(NetworkProvider[] networkProviderArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "responseNetworkSearch");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_telephone.packNetworkProviderArray(buffer, networkProviderArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSITelephoneListener)this.yyDestService).responseNetworkSearch(networkProviderArray, n);
    }

    public void responseAbortNetworkRegistration(int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "responseAbortNetworkRegistration");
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
        ((DSITelephoneListener)this.yyDestService).responseAbortNetworkRegistration(n);
    }

    public void responseAbortNetworkSearch(int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "responseAbortNetworkSearch");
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
        ((DSITelephoneListener)this.yyDestService).responseAbortNetworkSearch(n);
    }

    public void responseDialNumber(int n, SuppServiceResponseStruct suppServiceResponseStruct) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "responseDialNumber");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    Transport_telephone.packSuppServiceResponseStruct(buffer, suppServiceResponseStruct);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSITelephoneListener)this.yyDestService).responseDialNumber(n, suppServiceResponseStruct);
    }

    public void responseAcceptCall(int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "responseAcceptCall");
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
        ((DSITelephoneListener)this.yyDestService).responseAcceptCall(n);
    }

    public void responseHangupCall(int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "responseHangupCall");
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
        ((DSITelephoneListener)this.yyDestService).responseHangupCall(n);
    }

    public void responseSwapCalls(int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "responseSwapCalls");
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
        ((DSITelephoneListener)this.yyDestService).responseSwapCalls(n);
    }

    public void responseJoinCalls(int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "responseJoinCalls");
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
        ((DSITelephoneListener)this.yyDestService).responseJoinCalls(n);
    }

    public void responseSplitCall(int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "responseSplitCall");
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
        ((DSITelephoneListener)this.yyDestService).responseSplitCall(n);
    }

    public void responsePhoneEnable(int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "responsePhoneEnable");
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
        ((DSITelephoneListener)this.yyDestService).responsePhoneEnable(n);
    }

    public void responseChangeCode(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "responseChangeCode");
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
        ((DSITelephoneListener)this.yyDestService).responseChangeCode(n, n2);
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
        ((DSITelephoneListener)this.yyDestService).responseRestoreFactorySettings(n);
    }

    public void responseCallWaiting(CWResult[] cWResultArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "responseCallWaiting");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_telephone.packCWResultArray(buffer, cWResultArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSITelephoneListener)this.yyDestService).responseCallWaiting(cWResultArray, n);
    }

    public void responseCallForward(CFData2[] cFData2Array, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "responseCallForward");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_telephone.packCFData2Array(buffer, cFData2Array);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSITelephoneListener)this.yyDestService).responseCallForward(cFData2Array, n);
    }

    public void responseFacilityLock(FACData2[] fACData2Array, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "responseFacilityLock");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_telephone.packFACData2Array(buffer, fACData2Array);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSITelephoneListener)this.yyDestService).responseFacilityLock(fACData2Array, n);
    }

    public void responseCLIR(int n, int n2, int n3) {
        int n4 = this.yyTraceMode;
        if (n4 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "responseCLIR");
                if (n4 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n3);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSITelephoneListener)this.yyDestService).responseCLIR(n, n2, n3);
    }

    public void responseTelPower(int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "responseTelPower");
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
        ((DSITelephoneListener)this.yyDestService).responseTelPower(n);
    }

    public void responseServiceCodeAbort(int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "responseServiceCodeAbort");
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
        ((DSITelephoneListener)this.yyDestService).responseServiceCodeAbort(n);
    }

    public void responseEmergencyNumbers(String[] stringArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "responseEmergencyNumbers");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packStringArray(buffer, stringArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSITelephoneListener)this.yyDestService).responseEmergencyNumbers(stringArray, n);
    }

}

