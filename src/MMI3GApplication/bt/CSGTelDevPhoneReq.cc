/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CHBString.h"
#include "CSGTelDevPhone.h"

extern const CHBTraceInfo traceTelDevPhone __asm__("d_09cddca4");
extern const CHBTraceInfo traceTelDevPhoneHandsfree __asm__("d_09cddc98");

extern const int noRequestId __asm__("d_09931fc8");
extern const char msgSelectNetworkOperator[] __asm__("s_0952eda4");
extern const char msgSelectNetworkOperatorAbort[] __asm__("s_0952ee28");
extern const char msgSelectNetworkOperatorNoId[] __asm__("s_0952ee60");
extern const char msgReadOperatorList[] __asm__("s_0952eed4");
extern const char msgReadOperatorListAbort[] __asm__("s_0952ef00");
extern const char msgReadOperatorListNoId[] __asm__("s_0952ef30");
extern const char msgSetRingtoneAndVolume[] __asm__("s_0952f148");
extern const char msgWriteProductionData[] __asm__("s_0952f668");
extern const char msgDial[] __asm__("s_0952f760");
extern const char msgGetPINCount[] __asm__("s_0952ebc8");
extern const char msgGetAntennaStatus[] __asm__("s_0952ec3c");
extern const char msgGetHFPVersion[] __asm__("s_0952ecb0");
extern const char msgGetDriverInfo[] __asm__("s_0952ed28");
extern const char msgGetTemperature[] __asm__("s_0952f024");
extern const char msgReadRingtoneProperties[] __asm__("s_0952f09c");
extern const char msgSS_ReadIMEI[] __asm__("s_0952f464");
extern const char msgReadProductionData[] __asm__("s_0952f6e8");
extern const char msgHangupAll[] __asm__("s_0952f838");
extern const char msgAccept[] __asm__("s_0952f8a4");
extern const char msgHold[] __asm__("s_0952f98c");
extern const char msgResume[] __asm__("s_0952f9ec");
extern const char msgRH_Hold[] __asm__("s_0952fa50");
extern const char msgRH_Accept[] __asm__("s_0952fab8");
extern const char msgRH_Reject[] __asm__("s_0952fb24");
extern const char msgMPY_Swap[] __asm__("s_0952fb90");
extern const char msgMPY_Conference[] __asm__("s_0952fbf8");
extern const char msgMPY_Reject[] __asm__("s_0952fc6c");
extern const char msgMPY_Replace[] __asm__("s_0952fcd8");
extern const char msgMPY_CallTransfer[] __asm__("s_0952fdc4");
extern const char msgReadEmergencyNumbers[] __asm__("s_0952f1c4");
extern const char msgSetDriverMode[] __asm__("s_0952f558");
extern const char msgHangup[] __asm__("s_0952f7d0");
extern const char msgMemoryDial[] __asm__("s_0952f908");
extern const char msgMPY_Select[] __asm__("s_0952fd48");
extern const char msgSetHandsfree[] __asm__("s_0952fe3c");
extern const char msgSS_CallWaiting[] __asm__("s_0952f268");
extern const char msgSS_CLIR[] __asm__("s_0952f2b8");
extern const char msgSS_Unlock[] __asm__("s_0952f4ac");

void CSGTelDevPhone::requestGetPINCount()
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgGetPINCount);
    m_api.Call_GetPINCount(0);
}

void CSGTelDevPhone::requestGetAntennaStatus()
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgGetAntennaStatus);
    m_api.Call_DiagAntenna(0);
}

void CSGTelDevPhone::requestGetHFPVersion()
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgGetHFPVersion);
    m_api.Call_GetHFPVersion(0);
}

void CSGTelDevPhone::requestGetDriverInfo()
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgGetDriverInfo);
    m_api.Call_GetDriverInfo(0);
}

void CSGTelDevPhone::requestGetTemperature()
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgGetTemperature);
    m_api.Call_GetTemperature(0);
}

void CSGTelDevPhone::requestReadRingtoneProperties()
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgReadRingtoneProperties);
    m_api.Call_ReadRingtoneProperties(0);
}

void CSGTelDevPhone::requestSS_ReadIMEI()
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgSS_ReadIMEI);
    m_api.Call_ReadIMEI(0);
}

void CSGTelDevPhone::requestReadProductionData()
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgReadProductionData);
    m_api.Call_ReadProductionData(0);
}

void CSGTelDevPhone::requestHangupAll()
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgHangupAll);
    m_api.Call_HangupAll(0);
}

void CSGTelDevPhone::requestAccept()
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgAccept);
    m_api.Call_Accept(0);
}

void CSGTelDevPhone::requestHold()
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgHold);
    m_api.Call_Hold(0);
}

void CSGTelDevPhone::requestResume()
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgResume);
    m_api.Call_Resume(0);
}

void CSGTelDevPhone::requestRH_Hold()
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgRH_Hold);
    m_api.Call_RH_Hold(0);
}

void CSGTelDevPhone::requestRH_Accept()
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgRH_Accept);
    m_api.Call_RH_Accept(0);
}

void CSGTelDevPhone::requestRH_Reject()
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgRH_Reject);
    m_api.Call_RH_Reject(0);
}

void CSGTelDevPhone::requestMPY_Swap()
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgMPY_Swap);
    m_api.Call_MPY_Swap(0);
}

void CSGTelDevPhone::requestMPY_Conference()
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgMPY_Conference);
    m_api.Call_MPY_Conference(0);
}

void CSGTelDevPhone::requestMPY_Reject()
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgMPY_Reject);
    m_api.Call_MPY_Reject(0);
}

void CSGTelDevPhone::requestMPY_Replace()
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgMPY_Replace);
    m_api.Call_MPY_Replace(0);
}

void CSGTelDevPhone::requestMPY_CallTransfer()
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgMPY_CallTransfer);
    m_api.Call_MPY_CallTransfer(0);
}

void CSGTelDevPhone::requestReadEmergencyNumbers(const int &v)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgReadEmergencyNumbers, v);
    m_api.CallReadEmergencyNumbers(v, 0);
}

void CSGTelDevPhone::requestSetDriverMode(const int &v)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgSetDriverMode, v);
    m_api.CallSetDriverMode(v, 0);
}

void CSGTelDevPhone::requestHangup(const int &v)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgHangup, v);
    m_api.CallHangup(v, 0);
}

void CSGTelDevPhone::requestMemoryDial(const int &v)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgMemoryDial, v);
    m_api.CallMemoryDial(v, 0);
}

void CSGTelDevPhone::requestMPY_Select(const int &v)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgMPY_Select, v);
    m_api.CallMPY_Select(v, 0);
}

void CSGTelDevPhone::requestSetHandsfree(const int &v)
{
    CHBTrace trace(&traceTelDevPhoneHandsfree);
    trace.info(msgSetHandsfree, v);
    m_api.CallSetHandsfree(v, 0);
}

void CSGTelDevPhone::requestSS_CallWaiting(const int &a, const int &b)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgSS_CallWaiting);
    m_api.CallSS_CallWaiting(a, b, 0);
}

void CSGTelDevPhone::requestSS_CLIR(const int &a, const int &b)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgSS_CLIR);
    m_api.CallSS_CLIR(a, b, 0);
}

void CSGTelDevPhone::requestSS_Unlock(const int &a, const int &b)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgSS_Unlock);
    m_api.CallSS_Unlock(a, b, 0);
}

void CSGTelDevPhone::requestSelectNetworkOperator(const int &a, const int &b)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgSelectNetworkOperator);
    m_ids[3] = m_api.CallSelectNetworkOperator(a, b, 0);
}

void CSGTelDevPhone::requestSelectNetworkOperator_Abort()
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgSelectNetworkOperatorAbort);
    if (m_ids[3] != noRequestId) {
        m_api.abort(m_ids[3]);
        m_ids[3] = noRequestId;
    } else {
        trace.error(msgSelectNetworkOperatorNoId);
    }
}

void CSGTelDevPhone::requestReadOperatorList(const int &a)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgReadOperatorList);
    m_ids[2] = m_api.CallReadOperatorList(a, 0);
}

void CSGTelDevPhone::requestReadOperatorList_Abort()
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgReadOperatorListAbort);
    if (m_ids[2] != noRequestId) {
        m_api.abort(m_ids[2]);
        m_ids[2] = noRequestId;
    } else {
        trace.error(msgReadOperatorListNoId);
    }
}

void CSGTelDevPhone::requestSetRingtoneAndVolume(const int &tone, const int &vol)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgSetRingtoneAndVolume, tone, vol);
    m_api.CallSetRingtoneAndVolume(tone, vol, 0);
}

void CSGTelDevPhone::requestWriteProductionData(const CHBString &data)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgWriteProductionData, data.c_str());
    m_api.CallWriteProductionData(data, 0);
}

void CSGTelDevPhone::requestDial(const CHBString &number)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgDial, number.c_str());
    m_api.CallDial(number, 0);
}
