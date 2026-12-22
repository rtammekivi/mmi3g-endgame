/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/gcf */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 memset=0x0804b7cc StarRec_PAL_strcpy=0x0804c39c _ZN12Ctemicscpapi4sendEP9GCFStructP17CtemicscpCallback=0x089eb9f4 */
#include "CHBTrace.h"
#include "Ctemicphoneapi.h"

extern const CHBTraceInfo tracePhoneApi __asm__("d_09d835a8");
extern "C" void *memset(void *dst, int value, unsigned size);
extern "C" char *StarRec_PAL_strcpy(char *dst, const char *src);
extern const char sUnlock[] __asm__("s_099ecd44");
extern const char sDial[] __asm__("s_099ecd4c");
extern const char sHangup[] __asm__("s_099ecd54");
extern const char sSendDTMF[] __asm__("s_099ecdac");
extern const char sSetEventDestination[] __asm__("s_099ecdb8");
extern const char sSetHandsfree[] __asm__("s_099ecdd0");
extern const char sGetHandsfree[] __asm__("s_099ecde0");
extern const char sMpySelect[] __asm__("s_099ece54");
extern const char sMemoryDial[] __asm__("s_099ece60");
extern const char sHold[] __asm__("s_099ece6c");
extern const char sSmsPeekDetail[] __asm__("s_099ece98");
extern const char sSmsReadProperty[] __asm__("s_099ecea8");
extern const char sSmsDelete[] __asm__("s_099ecebc");
extern const char sSmsReadDetail[] __asm__("s_099ecec8");
extern const char sSmsSendPDU[] __asm__("s_099eced8");
extern const char sSsClir[] __asm__("s_099ecf50");
extern const char sGetBatteryCharge[] __asm__("s_099ecf6c");
extern const char sCallId[] __asm__("s_099ed1e0");
extern const char sPhoneSmsStorageSm[] __asm__("s_099ed344");
extern const char sPhoneSmsStorageMe[] __asm__("s_099ed35c");
extern const char sPhoneSmsStorageMt[] __asm__("s_099ed374");
extern const char sPhoneSmsStorageBm[] __asm__("s_099ed38c");
extern const char sPhoneSmsStorageTa[] __asm__("s_099ed3a4");
extern const char sPhoneSmsStorageSr[] __asm__("s_099ed3bc");
extern const char sStorage[] __asm__("s_099ed3d4");
extern const char sOnSMSReadPropertyNotAbleToExcuteCommand[] __asm__("s_099ed3dc");
extern const char sOnSMSReadPropertyNotAbleToFreeGCFStruct[] __asm__("s_099ed41c");
extern const char sPhoneLocktypePin[] __asm__("s_099ed4ac");
extern const char sPhoneLocktypePuk[] __asm__("s_099ed4c0");
extern const char sLockCodeType[] __asm__("s_099ed4d4");
extern const char sLockCode[] __asm__("s_099ed4e4");
extern const char sNumber[] __asm__("s_099ed664");
extern const char sSequence[] __asm__("s_099ed740");
extern const char sDestination[] __asm__("s_099ed980");
extern const char sOnGetHandsFreeNotAbleToExcuteComannd[] __asm__("s_099ed98c");
extern const char sOnGetHandsFreeNotAbleToFreeGCFStruct[] __asm__("s_099ed9c8");
extern const char sOnGetHandsFreeGetNotGcfStruct[] __asm__("s_099eda08");
extern const char sMode[] __asm__("s_099eda3c");
extern const char sPhoneHandsfreeOn[] __asm__("s_099eda44");
extern const char sPhoneHandsfreeOff[] __asm__("s_099eda58");
extern const char sOnHandsFreeOnOffNotAbleToExcuteComannd[] __asm__("s_099eda6c");
extern const char sIndex[] __asm__("s_099ee254");
extern const char sOnMemoryDialNotAbleToAppendS[] __asm__("s_099ee25c");
extern const char sOnMemoryDialNotAbleToFreeGCFStruct[] __asm__("s_099ee294");
extern const char sOnHoldNotAbleToFreeGCFStruct[] __asm__("s_099ee37c");
extern const char sOnSMSShowDetailsNotAbleToAppendS[] __asm__("s_099ee3b4");
extern const char sOnSMSShowDetailsNotAbleToFreeGCFStruct[] __asm__("s_099ee3f0");
extern const char sOnSMSDeleteNotAbleToAppendS[] __asm__("s_099ee5b8");
extern const char sOnSMSDeleteNotAbleToFreeGCFStruct[] __asm__("s_099ee5f0");
extern const char sOnSMSReadDetailsNotAbleToAppendS[] __asm__("s_099ee62c");
extern const char sOnSMSReadDetailsNotAbleToFreeGCFStruct[] __asm__("s_099ee668");
extern const char sPhoneSsactionDeactivate[] __asm__("s_099ee990");
extern const char sPhoneSsactionActivate[] __asm__("s_099ee9ac");
extern const char sPhoneSsactionQuery[] __asm__("s_099ee9c4");
extern const char sPhoneClirmodeDependant[] __asm__("s_099ee9dc");
extern const char sPhoneClirmodeInvoke[] __asm__("s_099ee9f8");
extern const char sPhoneClirmodeSuppress[] __asm__("s_099eea10");
extern const char sAction[] __asm__("s_099eea28");
extern const char sPdu[] __asm__("d_099eea84");

int Ctemicphoneapi::onDial(CtemicscpCallback *cookie, const CHBString &number)
{
    int ok = 1;
    CHBString cmd;
    CHBTrace trace(&tracePhoneApi);
    if (!m_connection)
        return 0;
    cmd = (CHBString(*m_connection) += sDial);
    GCFStruct *gcf = createGCFStruct(cmd.c_str());
    if (gcf) {
        if (GCFStruct_AppendStringFV(gcf, sNumber, number.c_str()))
            ok = 0;
        else if (!Ctemicscpapi::send(gcf, cookie))
            ok = 0;
        else
            m_redialId = gcf->id;
        if (GCFStruct_FreeGCFStruct(gcf))
            ok = 0;
    } else {
        ok = 0;
    }
    return ok;
}

int Ctemicphoneapi::onRedial(CtemicscpCallback *cookie)
{
    int ok = 1;
    CHBString cmd;
    CHBTrace trace(&tracePhoneApi);
    if (!m_connection)
        return 0;
    if (m_redialId) {
        cmd = (CHBString(*m_connection) += sDial);
        GCFStruct *gcf = createGCFStruct(cmd.c_str());
        if (gcf) {
            gcf->type = 3;
            gcf->id = m_redialId;
            if (!Ctemicscpapi::send(gcf, cookie))
                ok = 0;
            if (GCFStruct_FreeGCFStruct(gcf))
                ok = 0;
        } else {
            ok = 0;
        }
    }
    return ok;
}

int Ctemicphoneapi::onHangup(CtemicscpCallback *cookie, int callId)
{
    int ok = 1;
    CHBString cmd;
    CHBTrace trace(&tracePhoneApi);
    if (!m_connection)
        return 0;
    cmd = (CHBString(*m_connection) += sHangup);
    GCFStruct *gcf = createGCFStruct(cmd.c_str());
    if (gcf) {
        if (GCFStruct_AppendIntFV(gcf, sCallId, callId))
            ok = 0;
        else if (!Ctemicscpapi::send(gcf, cookie))
            ok = 0;
        if (GCFStruct_FreeGCFStruct(gcf))
            ok = 0;
    } else {
        ok = 0;
    }
    return ok;
}

int Ctemicphoneapi::onSendDTMF(CtemicscpCallback *cookie, const CHBString &sequence)
{
    int ok = 1;
    CHBString cmd;
    CHBTrace trace(&tracePhoneApi);
    if (!m_connection)
        return 0;
    cmd = (CHBString(*m_connection) += sSendDTMF);
    GCFStruct *gcf = createGCFStruct(cmd.c_str());
    if (gcf) {
        if (GCFStruct_AppendStringFV(gcf, sSequence, sequence.c_str()) == 0) {
            if (!Ctemicscpapi::send(gcf, cookie))
                ok = 0;
        } else {
            ok = 0;
        }
        if (GCFStruct_FreeGCFStruct(gcf))
            ok = 0;
    } else {
        ok = 0;
    }
    return ok;
}

int Ctemicphoneapi::onGetHandsfree(CtemicscpCallback *cookie)
{
    int ok = 1;
    CHBString cmd;
    CHBTrace trace(&tracePhoneApi);
    if (!m_connection)
        return 0;
    cmd = (CHBString(*m_connection) += sGetHandsfree);
    GCFStruct *gcf = createGCFStruct(cmd.c_str());
    if (gcf) {
        if (!Ctemicscpapi::send(gcf, cookie)) {
            trace.error(sOnGetHandsFreeNotAbleToExcuteComannd);
            ok = 0;
        }
        if (GCFStruct_FreeGCFStruct(gcf)) {
            trace.error(sOnGetHandsFreeNotAbleToFreeGCFStruct);
            ok = 0;
        }
    } else {
        trace.error(sOnGetHandsFreeGetNotGcfStruct);
        ok = 0;
    }
    return ok;
}

int Ctemicphoneapi::onSetHandsfree(CtemicscpCallback *cookie, int muted)
{
    int ok = 1;
    CHBString cmd;
    CHBTrace trace(&tracePhoneApi);
    if (!m_connection)
        return 0;
    cmd = (CHBString(*m_connection) += sSetHandsfree);
    GCFStruct *gcf = createGCFStruct(cmd.c_str());
    if (gcf) {
        int rc;
        if (!muted)
            rc = GCFStruct_AppendIdentFV(gcf, sMode, sPhoneHandsfreeOn);
        else
            rc = GCFStruct_AppendIdentFV(gcf, sMode, sPhoneHandsfreeOff);
        if (rc == 0) {
            if (!Ctemicscpapi::send(gcf, cookie)) {
                trace.error(sOnHandsFreeOnOffNotAbleToExcuteComannd);
                ok = 0;
            }
        } else {
            ok = 0;
        }
        if (GCFStruct_FreeGCFStruct(gcf))
            ok = 0;
    } else {
        ok = 0;
    }
    return ok;
}

int Ctemicphoneapi::onMPYSelect(CtemicscpCallback *cookie, int callId)
{
    int ok = 1;
    CHBString cmd;
    CHBTrace trace(&tracePhoneApi);
    if (!m_connection)
        return 0;
    cmd = (CHBString(*m_connection) += sMpySelect);
    GCFStruct *gcf = createGCFStruct(cmd.c_str());
    if (gcf) {
        if (GCFStruct_AppendIntFV(gcf, sCallId, callId))
            ok = 0;
        else if (!Ctemicscpapi::send(gcf, cookie))
            ok = 0;
        if (GCFStruct_FreeGCFStruct(gcf))
            ok = 0;
    } else {
        ok = 0;
    }
    return ok;
}

int Ctemicphoneapi::onMemoryDial(CtemicscpCallback *cookie, int index)
{
    int ok = 1;
    CHBString cmd;
    CHBTrace trace(&tracePhoneApi);
    if (!m_connection)
        return 0;
    cmd = (CHBString(*m_connection) += sMemoryDial);
    GCFStruct *gcf = createGCFStruct(cmd.c_str());
    if (gcf) {
        if (GCFStruct_AppendIntFV(gcf, sIndex, index)) {
            trace.error(sOnMemoryDialNotAbleToAppendS, sIndex);
            ok = 0;
        } else {
            if (!Ctemicscpapi::send(gcf, cookie))
                ok = 0;
        }
        if (GCFStruct_FreeGCFStruct(gcf)) {
            trace.error(sOnMemoryDialNotAbleToFreeGCFStruct);
            ok = 0;
        }
    } else {
        ok = 0;
    }
    return ok;
}

int Ctemicphoneapi::onHold(CtemicscpCallback *cookie)
{
    int ok = 1;
    CHBString cmd;
    CHBTrace trace(&tracePhoneApi);
    if (!m_connection)
        return 0;
    cmd = (CHBString(*m_connection) += sHold);
    GCFStruct *gcf = createGCFStruct(cmd.c_str());
    if (gcf) {
        if (!Ctemicscpapi::send(gcf, cookie))
            ok = 0;
        if (GCFStruct_FreeGCFStruct(gcf)) {
            trace.error(sOnHoldNotAbleToFreeGCFStruct);
            ok = 0;
        }
    } else {
        ok = 0;
    }
    return ok;
}

int Ctemicphoneapi::onSMSPeekDetail(CtemicscpCallback *cookie, int index)
{
    int ok = 1;
    CHBString cmd;
    CHBTrace trace(&tracePhoneApi);
    if (!m_connection)
        return 0;
    cmd = (CHBString(*m_connection) += sSmsPeekDetail);
    GCFStruct *gcf = createGCFStruct(cmd.c_str());
    if (gcf) {
        if (GCFStruct_AppendIdentFV(gcf, sStorage, sPhoneSmsStorageMt)) {
            trace.error(sOnSMSShowDetailsNotAbleToAppendS, sStorage);
            ok = 0;
        } else if (GCFStruct_AppendIntFV(gcf, sIndex, index)) {
            trace.error(sOnSMSShowDetailsNotAbleToAppendS, sIndex);
            ok = 0;
        } else {
            if (!Ctemicscpapi::send(gcf, cookie))
                ok = 0;
        }
        if (GCFStruct_FreeGCFStruct(gcf)) {
            trace.error(sOnSMSShowDetailsNotAbleToFreeGCFStruct);
            ok = 0;
        }
    } else {
        ok = 0;
    }
    return ok;
}

int Ctemicphoneapi::onSMSDelete(CtemicscpCallback *cookie, int index)
{
    int ok = 1;
    CHBString cmd;
    CHBTrace trace(&tracePhoneApi);
    if (!m_connection)
        return 0;
    cmd = (CHBString(*m_connection) += sSmsDelete);
    GCFStruct *gcf = createGCFStruct(cmd.c_str());
    if (gcf) {
        if (GCFStruct_AppendIdentFV(gcf, sStorage, sPhoneSmsStorageMt)) {
            trace.error(sOnSMSDeleteNotAbleToAppendS, sStorage);
            ok = 0;
        } else if (GCFStruct_AppendIntFV(gcf, sIndex, index)) {
            trace.error(sOnSMSDeleteNotAbleToAppendS, sIndex);
            ok = 0;
        } else {
            if (!Ctemicscpapi::send(gcf, cookie))
                ok = 0;
        }
        if (GCFStruct_FreeGCFStruct(gcf)) {
            trace.error(sOnSMSDeleteNotAbleToFreeGCFStruct);
            ok = 0;
        }
    } else {
        ok = 0;
    }
    return ok;
}

int Ctemicphoneapi::onSMSReadDetail(CtemicscpCallback *cookie, int index)
{
    int ok = 1;
    CHBString cmd;
    CHBTrace trace(&tracePhoneApi);
    if (!m_connection)
        return 0;
    cmd = (CHBString(*m_connection) += sSmsReadDetail);
    GCFStruct *gcf = createGCFStruct(cmd.c_str());
    if (gcf) {
        if (GCFStruct_AppendIdentFV(gcf, sStorage, sPhoneSmsStorageMt)) {
            trace.error(sOnSMSReadDetailsNotAbleToAppendS, sStorage);
            ok = 0;
        } else if (GCFStruct_AppendIntFV(gcf, sIndex, index)) {
            trace.error(sOnSMSReadDetailsNotAbleToAppendS, sIndex);
            ok = 0;
        } else {
            if (!Ctemicscpapi::send(gcf, cookie))
                ok = 0;
        }
        if (GCFStruct_FreeGCFStruct(gcf)) {
            trace.error(sOnSMSReadDetailsNotAbleToFreeGCFStruct);
            ok = 0;
        }
    } else {
        ok = 0;
    }
    return ok;
}

int Ctemicphoneapi::onSMSSendPDU(CtemicscpCallback *cookie, const CHBString &pdu)
{
    int ok = 1;
    CHBString cmd;
    CHBTrace trace(&tracePhoneApi);
    if (!m_connection)
        return 0;
    cmd = (CHBString(*m_connection) += sSmsSendPDU);
    GCFStruct *gcf = createGCFStruct(cmd.c_str());
    if (gcf) {
        if (GCFStruct_AppendStringFV(gcf, sPdu, pdu.c_str()))
            ok = 0;
        else if (!Ctemicscpapi::send(gcf, cookie))
            ok = 0;
        if (GCFStruct_FreeGCFStruct(gcf))
            ok = 0;
    } else {
        ok = 0;
    }
    return ok;
}

int Ctemicphoneapi::onGetBatteryCharge(CtemicscpCallback *cookie)
{
    int ok = 1;
    CHBString cmd;
    CHBTrace trace(&tracePhoneApi);
    if (!m_connection)
        return 0;
    cmd = (CHBString(*m_connection) += sGetBatteryCharge);
    GCFStruct *gcf = createGCFStruct(cmd.c_str());
    if (!gcf)
        return 0;
    if (!Ctemicscpapi::send(gcf, cookie))
        ok = 0;
    if (GCFStruct_FreeGCFStruct(gcf))
        ok = 0;
    return ok;
}

int Ctemicphoneapi::onSMSReadProperty(CtemicscpCallback *cookie, int storage)
{
    int ok = 1;
    CHBString cmd;
    CHBTrace trace(&tracePhoneApi);
    const char *name;
    if (!m_connection)
        return 0;
    switch (storage) {
    case 0:
        name = sPhoneSmsStorageSm;
        break;
    case 1:
        name = sPhoneSmsStorageMe;
        break;
    case 2:
        name = sPhoneSmsStorageMt;
        break;
    case 3:
        name = sPhoneSmsStorageBm;
        break;
    case 4:
        name = sPhoneSmsStorageTa;
        break;
    case 5:
        name = sPhoneSmsStorageSr;
        break;
    default:
        return 0;
    }
    cmd = (CHBString(*m_connection) += sSmsReadProperty);
    GCFStruct *gcf = createGCFStruct(cmd.c_str());
    if (!gcf) {
        ok = 0;
    } else {
        if (!GCFStruct_AppendIdentFV(gcf, sStorage, name) && !Ctemicscpapi::send(gcf, cookie)) {
            trace.error(sOnSMSReadPropertyNotAbleToExcuteCommand);
            ok = 0;
        }
        if (GCFStruct_FreeGCFStruct(gcf)) {
            trace.error(sOnSMSReadPropertyNotAbleToFreeGCFStruct);
            ok = 0;
        }
    }
    return ok;
}

void Ctemicphoneapi::setEventDestination()
{
    CHBString cmd;
    CHBTrace trace(&tracePhoneApi);
    if (!m_connection)
        return;
    cmd = (CHBString(*m_connection) += sSetEventDestination);
    GCFStruct *gcf = createGCFStruct(cmd.c_str());
    if (gcf) {
        if (!GCFStruct_AppendStringFV(gcf, sDestination, name()))
            Ctemicscpapi::send(gcf, 0);
        if (GCFStruct_FreeGCFStruct(gcf))
            GCFStruct_FreeGCFStruct(gcf);
    }
}

int Ctemicphoneapi::onUnlock(CtemicscpCallback *cookie, int type, const CHBString &code)
{
    int ok = 1;
    CHBString cmd;
    char lockType[25];
    memset(lockType, 0, sizeof lockType);
    CHBTrace trace(&tracePhoneApi);
    if (!m_connection)
        return 0;
    cmd = (CHBString(*m_connection) += sUnlock);
    GCFStruct *gcf = createGCFStruct(cmd.c_str());
    if (!gcf) {
        ok = 0;
    } else {
        switch (type) {
        case 1:
        case 2:
            StarRec_PAL_strcpy(lockType, sPhoneLocktypePin);
            break;
        case 3:
        case 4:
            StarRec_PAL_strcpy(lockType, sPhoneLocktypePuk);
            break;
        default:
            ok = 0;
            break;
        }
        if (ok) {
            if (GCFStruct_AppendIdentFV(gcf, sLockCodeType, lockType))
                ok = 0;
            if (GCFStruct_AppendStringFV(gcf, sLockCode, code.c_str()))
                ok = 0;
            if (!Ctemicscpapi::send(gcf, cookie))
                ok = 0;
            if (GCFStruct_FreeGCFStruct(gcf))
                ok = 0;
        }
    }
    return ok;
}

int Ctemicphoneapi::onCLIR(CtemicscpCallback *cookie, int action, int mode)
{
    int ok = 1;
    CHBString cmd;
    register int zero __asm__("r0") = 0;
    const char *actionName = (const char *)zero;
    const char *modeName;
    CHBTrace trace(&tracePhoneApi);
    if (!m_connection)
        return 0;
    cmd = (CHBString(*m_connection) += sSsClir);
    GCFStruct *gcf = createGCFStruct(cmd.c_str());
    if (gcf) {
        switch (action) {
        case 0:
            actionName = sPhoneSsactionDeactivate;
            break;
        case 1:
            actionName = sPhoneSsactionActivate;
            break;
        case 2:
            actionName = sPhoneSsactionQuery;
            break;
        default:
            ok = 0;
            break;
        }
        switch (mode) {
        case 0:
            modeName = sPhoneClirmodeDependant;
            break;
        case 1:
            modeName = sPhoneClirmodeInvoke;
            break;
        case 2:
            modeName = sPhoneClirmodeSuppress;
            break;
        default:
            ok = 0;
            break;
        }
        if (ok) {
            if (GCFStruct_AppendIdentFV(gcf, sAction, actionName))
                ok = 0;
            else if (GCFStruct_AppendIdentFV(gcf, sMode, modeName))
                ok = 0;
            else if (ok == 1) {
                if (!Ctemicscpapi::send(gcf, cookie))
                    ok = 0;
            }
            if (GCFStruct_FreeGCFStruct(gcf))
                ok = 0;
        }
    } else {
        ok = 0;
    }
    return ok;
}
