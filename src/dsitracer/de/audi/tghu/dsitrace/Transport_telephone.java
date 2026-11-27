/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.telephone.ActivationStateStruct
 *  org.dsi.ifc.telephone.CFData1
 *  org.dsi.ifc.telephone.CFData2
 *  org.dsi.ifc.telephone.CWResult
 *  org.dsi.ifc.telephone.CallDuration
 *  org.dsi.ifc.telephone.CallInformation
 *  org.dsi.ifc.telephone.FACData1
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

import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.TransportUtils;
import org.dsi.ifc.telephone.ActivationStateStruct;
import org.dsi.ifc.telephone.CFData1;
import org.dsi.ifc.telephone.CFData2;
import org.dsi.ifc.telephone.CWResult;
import org.dsi.ifc.telephone.CallDuration;
import org.dsi.ifc.telephone.CallInformation;
import org.dsi.ifc.telephone.FACData1;
import org.dsi.ifc.telephone.FACData2;
import org.dsi.ifc.telephone.LockStateStruct;
import org.dsi.ifc.telephone.NADTemperatureStruct;
import org.dsi.ifc.telephone.NetworkIdentifiers;
import org.dsi.ifc.telephone.NetworkProvider;
import org.dsi.ifc.telephone.NetworkProviderName;
import org.dsi.ifc.telephone.RegisterStateStruct;
import org.dsi.ifc.telephone.ServiceCodeTypeStruct;
import org.dsi.ifc.telephone.SuppServiceResponseStruct;

public final class Transport_telephone
extends TransportUtils {

    public static void packActivationStateStruct(Buffer buffer, ActivationStateStruct activationStateStruct) {
        if (activationStateStruct == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.telephone.ActivationStateStruct.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(activationStateStruct.telActivationState));
        buffer.append(":");
        buffer.append(Integer.toString(activationStateStruct.telMode));
        buffer.append(":");
        buffer.append(Short.toString(activationStateStruct.telFeat));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(activationStateStruct.telHFPVersion));
        buffer.append("}");
    }

    public static void packActivationStateStructArray(Buffer buffer, ActivationStateStruct[] activationStateStructArray) {
        if (activationStateStructArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.telephone.ActivationStateStruct.class.getName());
        buffer.append("[]");
        for (int i = 0; i < activationStateStructArray.length; ++i) {
            buffer.append(":");
            Transport_telephone.packActivationStateStruct(buffer, activationStateStructArray[i]);
        }
        buffer.append("}");
    }

    public static void packCFData1(Buffer buffer, CFData1 cFData1) {
        if (cFData1 == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.telephone.CFData1.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(cFData1.telCFMode));
        buffer.append(":");
        buffer.append(Integer.toString(cFData1.telCFCondition));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(cFData1.telCFNumber));
        buffer.append(":");
        buffer.append(Short.toString(cFData1.telClass));
        buffer.append(":");
        buffer.append(Short.toString(cFData1.telNumType));
        buffer.append(":");
        buffer.append(Short.toString(cFData1.telCFTime));
        buffer.append("}");
    }

    public static void packCFData1Array(Buffer buffer, CFData1[] cFData1Array) {
        if (cFData1Array == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.telephone.CFData1.class.getName());
        buffer.append("[]");
        for (int i = 0; i < cFData1Array.length; ++i) {
            buffer.append(":");
            Transport_telephone.packCFData1(buffer, cFData1Array[i]);
        }
        buffer.append("}");
    }

    public static void packCFData2(Buffer buffer, CFData2 cFData2) {
        if (cFData2 == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.telephone.CFData2.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(cFData2.telCFStatus));
        buffer.append(":");
        buffer.append(Integer.toString(cFData2.telCFCondition));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(cFData2.telCFNumber));
        buffer.append(":");
        buffer.append(Short.toString(cFData2.telClass));
        buffer.append(":");
        buffer.append(Short.toString(cFData2.telNumType));
        buffer.append(":");
        buffer.append(Short.toString(cFData2.telCFTime));
        buffer.append("}");
    }

    public static void packCFData2Array(Buffer buffer, CFData2[] cFData2Array) {
        if (cFData2Array == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.telephone.CFData2.class.getName());
        buffer.append("[]");
        for (int i = 0; i < cFData2Array.length; ++i) {
            buffer.append(":");
            Transport_telephone.packCFData2(buffer, cFData2Array[i]);
        }
        buffer.append("}");
    }

    public static void packCWResult(Buffer buffer, CWResult cWResult) {
        if (cWResult == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.telephone.CWResult.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(cWResult.telCWStatus));
        buffer.append(":");
        buffer.append(Short.toString(cWResult.telClass));
        buffer.append("}");
    }

    public static void packCWResultArray(Buffer buffer, CWResult[] cWResultArray) {
        if (cWResultArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.telephone.CWResult.class.getName());
        buffer.append("[]");
        for (int i = 0; i < cWResultArray.length; ++i) {
            buffer.append(":");
            Transport_telephone.packCWResult(buffer, cWResultArray[i]);
        }
        buffer.append("}");
    }

    public static void packCallDuration(Buffer buffer, CallDuration callDuration) {
        if (callDuration == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.telephone.CallDuration.class.getName());
        buffer.append(":");
        buffer.append(Short.toString(callDuration.telCallID));
        buffer.append(":");
        buffer.append(Integer.toString(callDuration.telElapsedTime));
        buffer.append("}");
    }

    public static void packCallDurationArray(Buffer buffer, CallDuration[] callDurationArray) {
        if (callDurationArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.telephone.CallDuration.class.getName());
        buffer.append("[]");
        for (int i = 0; i < callDurationArray.length; ++i) {
            buffer.append(":");
            Transport_telephone.packCallDuration(buffer, callDurationArray[i]);
        }
        buffer.append("}");
    }

    public static void packCallInformation(Buffer buffer, CallInformation callInformation) {
        if (callInformation == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.telephone.CallInformation.class.getName());
        buffer.append(":");
        buffer.append(Short.toString(callInformation.telCallID));
        buffer.append(":");
        buffer.append(Integer.toString(callInformation.telCallState));
        buffer.append(":");
        buffer.append(Integer.toString(callInformation.telMpty));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(callInformation.telRemName));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(callInformation.telRemNumber));
        buffer.append(":");
        buffer.append(Short.toString(callInformation.telNumType));
        buffer.append(":");
        buffer.append(Integer.toString(callInformation.telCallType));
        buffer.append("}");
    }

    public static void packCallInformationArray(Buffer buffer, CallInformation[] callInformationArray) {
        if (callInformationArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.telephone.CallInformation.class.getName());
        buffer.append("[]");
        for (int i = 0; i < callInformationArray.length; ++i) {
            buffer.append(":");
            Transport_telephone.packCallInformation(buffer, callInformationArray[i]);
        }
        buffer.append("}");
    }

    public static void packFACData1(Buffer buffer, FACData1 fACData1) {
        if (fACData1 == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.telephone.FACData1.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(fACData1.telFACMode));
        buffer.append(":");
        buffer.append(Integer.toString(fACData1.telFacility));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(fACData1.telFACPwd));
        buffer.append(":");
        buffer.append(Short.toString(fACData1.telClass));
        buffer.append("}");
    }

    public static void packFACData1Array(Buffer buffer, FACData1[] fACData1Array) {
        if (fACData1Array == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.telephone.FACData1.class.getName());
        buffer.append("[]");
        for (int i = 0; i < fACData1Array.length; ++i) {
            buffer.append(":");
            Transport_telephone.packFACData1(buffer, fACData1Array[i]);
        }
        buffer.append("}");
    }

    public static void packFACData2(Buffer buffer, FACData2 fACData2) {
        if (fACData2 == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.telephone.FACData2.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(fACData2.telFACStatus));
        buffer.append(":");
        buffer.append(Integer.toString(fACData2.telFacility));
        buffer.append(":");
        buffer.append(Short.toString(fACData2.telClass));
        buffer.append("}");
    }

    public static void packFACData2Array(Buffer buffer, FACData2[] fACData2Array) {
        if (fACData2Array == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.telephone.FACData2.class.getName());
        buffer.append("[]");
        for (int i = 0; i < fACData2Array.length; ++i) {
            buffer.append(":");
            Transport_telephone.packFACData2(buffer, fACData2Array[i]);
        }
        buffer.append("}");
    }

    public static void packLockStateStruct(Buffer buffer, LockStateStruct lockStateStruct) {
        if (lockStateStruct == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.telephone.LockStateStruct.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(lockStateStruct.telLockState));
        buffer.append(":");
        buffer.append(Integer.toString(lockStateStruct.telRetryCounter));
        buffer.append("}");
    }

    public static void packLockStateStructArray(Buffer buffer, LockStateStruct[] lockStateStructArray) {
        if (lockStateStructArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.telephone.LockStateStruct.class.getName());
        buffer.append("[]");
        for (int i = 0; i < lockStateStructArray.length; ++i) {
            buffer.append(":");
            Transport_telephone.packLockStateStruct(buffer, lockStateStructArray[i]);
        }
        buffer.append("}");
    }

    public static void packNADTemperatureStruct(Buffer buffer, NADTemperatureStruct nADTemperatureStruct) {
        if (nADTemperatureStruct == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.telephone.NADTemperatureStruct.class.getName());
        buffer.append(":");
        buffer.append(Short.toString(nADTemperatureStruct.telNADTemperature));
        buffer.append(":");
        buffer.append(Integer.toString(nADTemperatureStruct.telNADTemperatureLevel));
        buffer.append("}");
    }

    public static void packNADTemperatureStructArray(Buffer buffer, NADTemperatureStruct[] nADTemperatureStructArray) {
        if (nADTemperatureStructArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.telephone.NADTemperatureStruct.class.getName());
        buffer.append("[]");
        for (int i = 0; i < nADTemperatureStructArray.length; ++i) {
            buffer.append(":");
            Transport_telephone.packNADTemperatureStruct(buffer, nADTemperatureStructArray[i]);
        }
        buffer.append("}");
    }

    public static void packNetworkIdentifiers(Buffer buffer, NetworkIdentifiers networkIdentifiers) {
        if (networkIdentifiers == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.telephone.NetworkIdentifiers.class.getName());
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(networkIdentifiers.iMSI));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(networkIdentifiers.sIMID));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(networkIdentifiers.nAD_IMEI));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(networkIdentifiers.mE_IMEI));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(networkIdentifiers.mE_BDADDR));
        buffer.append(":");
        buffer.append(Integer.toString(networkIdentifiers.telNetIdAvail_IMSI));
        buffer.append(":");
        buffer.append(Integer.toString(networkIdentifiers.telNetIdAvail_SIMID));
        buffer.append(":");
        buffer.append(Integer.toString(networkIdentifiers.telNetIdAvail_NAD_IMEI));
        buffer.append(":");
        buffer.append(Integer.toString(networkIdentifiers.telNetIdAvail_ME_IMEI));
        buffer.append(":");
        buffer.append(Integer.toString(networkIdentifiers.telNetIdAvail_ME_BDADDR));
        buffer.append("}");
    }

    public static void packNetworkIdentifiersArray(Buffer buffer, NetworkIdentifiers[] networkIdentifiersArray) {
        if (networkIdentifiersArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.telephone.NetworkIdentifiers.class.getName());
        buffer.append("[]");
        for (int i = 0; i < networkIdentifiersArray.length; ++i) {
            buffer.append(":");
            Transport_telephone.packNetworkIdentifiers(buffer, networkIdentifiersArray[i]);
        }
        buffer.append("}");
    }

    public static void packNetworkProvider(Buffer buffer, NetworkProvider networkProvider) {
        if (networkProvider == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.telephone.NetworkProvider.class.getName());
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(networkProvider.telLongProviderName));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(networkProvider.telNumProviderName));
        buffer.append(":");
        buffer.append(Integer.toString(networkProvider.telProviderState));
        buffer.append("}");
    }

    public static void packNetworkProviderArray(Buffer buffer, NetworkProvider[] networkProviderArray) {
        if (networkProviderArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.telephone.NetworkProvider.class.getName());
        buffer.append("[]");
        for (int i = 0; i < networkProviderArray.length; ++i) {
            buffer.append(":");
            Transport_telephone.packNetworkProvider(buffer, networkProviderArray[i]);
        }
        buffer.append("}");
    }

    public static void packNetworkProviderName(Buffer buffer, NetworkProviderName networkProviderName) {
        if (networkProviderName == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.telephone.NetworkProviderName.class.getName());
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(networkProviderName.telLongProviderName));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(networkProviderName.telNumProviderName));
        buffer.append(":");
        buffer.append(Integer.toString(networkProviderName.telRegMode));
        buffer.append("}");
    }

    public static void packNetworkProviderNameArray(Buffer buffer, NetworkProviderName[] networkProviderNameArray) {
        if (networkProviderNameArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.telephone.NetworkProviderName.class.getName());
        buffer.append("[]");
        for (int i = 0; i < networkProviderNameArray.length; ++i) {
            buffer.append(":");
            Transport_telephone.packNetworkProviderName(buffer, networkProviderNameArray[i]);
        }
        buffer.append("}");
    }

    public static void packRegisterStateStruct(Buffer buffer, RegisterStateStruct registerStateStruct) {
        if (registerStateStruct == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.telephone.RegisterStateStruct.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(registerStateStruct.telRegisterState));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(registerStateStruct.telLongProviderName));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(registerStateStruct.telNumProviderName));
        buffer.append(":");
        buffer.append(Integer.toString(registerStateStruct.telRegMode));
        buffer.append("}");
    }

    public static void packRegisterStateStructArray(Buffer buffer, RegisterStateStruct[] registerStateStructArray) {
        if (registerStateStructArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.telephone.RegisterStateStruct.class.getName());
        buffer.append("[]");
        for (int i = 0; i < registerStateStructArray.length; ++i) {
            buffer.append(":");
            Transport_telephone.packRegisterStateStruct(buffer, registerStateStructArray[i]);
        }
        buffer.append("}");
    }

    public static void packServiceCodeTypeStruct(Buffer buffer, ServiceCodeTypeStruct serviceCodeTypeStruct) {
        if (serviceCodeTypeStruct == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.telephone.ServiceCodeTypeStruct.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(serviceCodeTypeStruct.telDialNumberType));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(serviceCodeTypeStruct.telServiceCode));
        buffer.append(":");
        buffer.append(Integer.toString(serviceCodeTypeStruct.telServiceCodeRequestType));
        buffer.append("}");
    }

    public static void packServiceCodeTypeStructArray(Buffer buffer, ServiceCodeTypeStruct[] serviceCodeTypeStructArray) {
        if (serviceCodeTypeStructArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.telephone.ServiceCodeTypeStruct.class.getName());
        buffer.append("[]");
        for (int i = 0; i < serviceCodeTypeStructArray.length; ++i) {
            buffer.append(":");
            Transport_telephone.packServiceCodeTypeStruct(buffer, serviceCodeTypeStructArray[i]);
        }
        buffer.append("}");
    }

    public static void packSuppServiceResponseStruct(Buffer buffer, SuppServiceResponseStruct suppServiceResponseStruct) {
        if (suppServiceResponseStruct == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.telephone.SuppServiceResponseStruct.class.getName());
        buffer.append(":");
        Transport_telephone.packCWResultArray(buffer, suppServiceResponseStruct.telCWResult);
        buffer.append(":");
        Transport_telephone.packCFData2Array(buffer, suppServiceResponseStruct.telCFData2);
        buffer.append(":");
        Transport_telephone.packFACData2Array(buffer, suppServiceResponseStruct.telFACData2);
        buffer.append(":");
        buffer.append(Integer.toString(suppServiceResponseStruct.telCLIRState));
        buffer.append(":");
        buffer.append(Integer.toString(suppServiceResponseStruct.telCLIRNWState));
        buffer.append(":");
        buffer.append(Integer.toString(suppServiceResponseStruct.telServiceStat));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(suppServiceResponseStruct.telResponseText));
        buffer.append("}");
    }

    public static void packSuppServiceResponseStructArray(Buffer buffer, SuppServiceResponseStruct[] suppServiceResponseStructArray) {
        if (suppServiceResponseStructArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.telephone.SuppServiceResponseStruct.class.getName());
        buffer.append("[]");
        for (int i = 0; i < suppServiceResponseStructArray.length; ++i) {
            buffer.append(":");
            Transport_telephone.packSuppServiceResponseStruct(buffer, suppServiceResponseStructArray[i]);
        }
        buffer.append("}");
    }

}

