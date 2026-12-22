/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN7CHBListIcEC1Ev=0x0835cd10 _ZN7CHBListIcED1Ev=0x0835cd58 */
#include "CEngineeringAccessPresCtrl.h"

extern const CHBTraceInfo traceSendInt __asm__("d_09d04e14");
extern const CHBTraceInfo traceSendString __asm__("d_09d04dfc");
extern const CHBTraceInfo traceSendBuffer __asm__("d_09d04e08");
extern const CHBTraceInfo traceSendPending __asm__("d_09d04df0");

extern const char sIntAvailable[] __asm__("s_096e66cc");
extern const char sIntFailed[] __asm__("s_096e66f4");
extern const char sIntDummy[] __asm__("s_096e673c");
extern const char sIntInvalidKey[] __asm__("s_096e6778");
extern const char sIntError[] __asm__("s_096e67a0");
extern const char sStringAvailable[] __asm__("s_096e67e0");
extern const char sNotAvailable[] __asm__("s_096e6808");
extern const char sStringFailed[] __asm__("s_096e6818");
extern const char sStringDummy[] __asm__("s_096e6860");
extern const char sInvalidKey[] __asm__("s_096e6898");
extern const char sStringInvalidKey[] __asm__("s_096e68a4");
extern const char sErrorOccured[] __asm__("s_096e68c8");
extern const char sStringError[] __asm__("s_096e68dc");
extern const char sBufferAvailable[] __asm__("s_096e6918");
extern const char sBufferFailed[] __asm__("s_096e6950");
extern const char sBufferDummy[] __asm__("s_096e69a4");
extern const char sBufferInvalidKey[] __asm__("s_096e69e0");
extern const char sBufferError[] __asm__("s_096e6a10");
extern const char sWriteIntFailed[] __asm__("s_096e6a5c");
extern const char sWriteBufferFailed[] __asm__("s_096e6a80");
extern const char sWriteStringFailed[] __asm__("s_096e6aa8");
extern const char sTransactionFailed[] __asm__("s_096e6ad0");
extern const char sDeviceBusy[] __asm__("s_096e6ae8");

void CEngineeringAccessPresCtrlBase::sendInt(const EngKey &key, int &value, const int &status)
{
    CHBTrace trace(&traceSendInt);
    switch (status) {
    case ENG_OK:
        trace.info(sIntAvailable, key, value);
        break;
    case ENG_TRANSACTION_FAILED:
        trace.info(sIntFailed, key);
        value = -1;
        break;
    case ENG_NOT_AVAILABLE_YET:
        trace.info(sIntDummy, key, value);
        value = -1;
        break;
    case ENG_INVALID_KEY:
        trace.info(sIntInvalidKey, key);
        value = -1;
        break;
    default:
        trace.info(sIntError, key, status);
        value = -1;
        break;
    }
    m_listener->responseReadInt(1, key, value, status);
}

void CEngineeringAccessPresCtrlBase::sendString(const EngKey &key, CHBString &value, const int &status)
{
    CHBTrace trace(&traceSendString);
    switch (status) {
    case ENG_OK:
        if (trace.isEnabled(64))
            trace.debug(sStringAvailable, key, value.c_str());
        break;
    case ENG_TRANSACTION_FAILED:
        value = sNotAvailable;
        if (trace.isEnabled(64))
            trace.debug(sStringFailed, key, value.c_str());
        break;
    case ENG_NOT_AVAILABLE_YET:
        if (trace.isEnabled(64))
            trace.debug(sStringDummy, key, value.c_str());
        break;
    case ENG_INVALID_KEY:
        value = sInvalidKey;
        if (trace.isEnabled(64))
            trace.debug(sStringInvalidKey, key, value.c_str());
        break;
    default:
        value.format(sErrorOccured, status);
        if (trace.isEnabled(64))
            trace.debug(sStringError, key, status, value.c_str());
        break;
    }
    m_listener->responseReadString(1, key, value, status);
}

void CEngineeringAccessPresCtrlBase::sendInt(const EngKey &key)
{
    CHBTrace trace(&traceSendInt);
    switch (m_status) {
    case ENG_OK:
        trace.info(sIntAvailable, key, m_int);
        break;
    case ENG_TRANSACTION_FAILED:
        trace.info(sIntFailed, key);
        m_int = -1;
        break;
    case ENG_NOT_AVAILABLE_YET:
        trace.info(sIntDummy, key, m_int);
        m_int = -1;
        break;
    case ENG_INVALID_KEY:
        trace.info(sIntInvalidKey, key);
        m_int = -1;
        break;
    default:
        trace.info(sIntError, key, m_status);
        m_int = -1;
        break;
    }
    m_listener->responseReadInt(1, key, m_int, m_status);
    m_int = -1;
}

void CEngineeringAccessPresCtrlBase::sendString(const EngKey &key)
{
    CHBTrace trace(&traceSendString);
    switch (m_status) {
    case ENG_OK:
        if (trace.isEnabled(64))
            trace.debug(sStringAvailable, key, m_string.c_str());
        break;
    case ENG_TRANSACTION_FAILED:
        m_string = sNotAvailable;
        if (trace.isEnabled(64))
            trace.debug(sStringFailed, key, m_string.c_str());
        break;
    case ENG_NOT_AVAILABLE_YET:
        if (trace.isEnabled(64))
            trace.debug(sStringDummy, key, m_string.c_str());
        break;
    case ENG_INVALID_KEY:
        m_string = sInvalidKey;
        if (trace.isEnabled(64))
            trace.debug(sStringInvalidKey, key, m_string.c_str());
        break;
    default:
        m_string.format(sErrorOccured, m_status);
        if (trace.isEnabled(64))
            trace.debug(sStringError, key, m_status, m_string.c_str());
        break;
    }
    m_listener->responseReadString(1, key, m_string, m_status);
    m_string.truncate(0);
}

void CEngineeringAccessPresCtrlBase::sendBuffer(const EngKey &key)
{
    CHBTrace trace(&traceSendBuffer);
    switch (m_status) {
    case ENG_OK:
        trace.info(sBufferAvailable, key);
        break;
    case ENG_TRANSACTION_FAILED:
        hbBufferResize(&m_buffer, 0, 0);
        trace.info(sBufferFailed, key);
        break;
    case ENG_NOT_AVAILABLE_YET:
        trace.info(sBufferDummy, key);
        break;
    case ENG_INVALID_KEY:
        hbBufferResize(&m_buffer, 0, 0);
        trace.info(sBufferInvalidKey, key);
        break;
    default:
        hbBufferResize(&m_buffer, 0, 0);
        trace.info(sBufferError, key, m_status);
        break;
    }
    m_listener->responseReadBuffer(1, key, m_buffer, m_status);
    hbBufferResize(&m_buffer, 0, 0);
}

void CEngineeringAccessPresCtrlBase::sendBuffer(const EngKey &key, CHBList<char> &value, const int &status)
{
    CHBTrace trace(&traceSendBuffer);
    switch (status) {
    case ENG_OK:
        trace.info(sBufferAvailable, key);
        break;
    case ENG_TRANSACTION_FAILED:
        hbBufferResize(&value, 0, 0);
        trace.info(sBufferFailed, key);
        break;
    case ENG_NOT_AVAILABLE_YET:
        trace.info(sBufferDummy, key);
        break;
    case ENG_INVALID_KEY:
        hbBufferResize(&value, 0, 0);
        trace.info(sBufferInvalidKey, key);
        break;
    default:
        hbBufferResize(&value, 0, 0);
        trace.info(sBufferError, key, status);
        break;
    }
    m_listener->responseReadBuffer(1, key, value, status);
}

void CEngineeringAccessPresCtrlBase::abortRequest(EngRequest request, int result)
{
    CHBTrace trace(&traceSendPending);
    int value = 0;
    CHBList<char> buffer;
    CHBString string;
    switch (m_request.type) {
    case ENG_READ_INT:
        sendInt(m_request.key, value, ENG_TRANSACTION_FAILED);
        break;
    case ENG_READ_BUFFER:
        sendBuffer(m_request.key, buffer, ENG_TRANSACTION_FAILED);
        break;
    case ENG_READ_STRING:
        sendString(m_request.key, string, ENG_TRANSACTION_FAILED);
        break;
    case ENG_WRITE_INT:
        trace.info(sWriteIntFailed, m_request.key);
        m_listener->responseWriteInt(1, request.key, result);
        break;
    case ENG_WRITE_BUFFER:
        trace.info(sWriteBufferFailed, m_request.key);
        m_listener->responseWriteBuffer(1, request.key, result);
        break;
    case ENG_WRITE_STRING:
        trace.info(sWriteStringFailed, m_request.key);
        m_listener->responseWriteString(1, request.key, result);
        break;
    }
    switch (result) {
    case ENG_TRANSACTION_FAILED:
        trace.info(sTransactionFailed);
        break;
    case ENG_BUSY:
        trace.info(sDeviceBusy);
        break;
    }
}
