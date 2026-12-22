/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CEngineeringAccess.h"

extern const CHBTraceInfo tiSerialWriteInt __asm__("d_09d04330");
extern const char sWriteInt[] __asm__("s_096d0240");
extern const char sInvalidEtc[] __asm__("s_096d0284");
extern const char sInvalidVics[] __asm__("s_096d02dc");
extern const char sInvalidIpod[] __asm__("s_096d0330");
extern const char sNotReached[] __asm__("s_096d0384");
extern const char sSent[] __asm__("s_096d03ec");
extern const char sInvalidKey[] __asm__("s_096d0450");

void CEngineeringAccessSerialIfTest::requestWriteInt(const long long &key, const int &value)
{
    CHBTrace trace(&tiSerialWriteInt);
    trace.info(sWriteInt, key);
    m_result = 4;
    switch (key) {
    case 0x1a0000:
        switch (value) {
        case 0:
            m_etc->stop();
            m_result = 0;
            break;
        case 1:
            m_etc->start();
            m_result = 0;
            break;
        default:
            trace.info(sInvalidEtc, value);
            break;
        }
        break;
    case 0x1a000e:
        m_ipod->startIpodVersion();
        m_result = 0;
        break;
    case 0x1a0005:
        switch (value) {
        case 0:
            m_vics->stop();
            m_result = 0;
            break;
        case 1:
            m_vics->start();
            m_result = 0;
            break;
        default:
            trace.info(sInvalidVics, value);
            break;
        }
        break;
    case 0x1a000a:
        switch (value) {
        case 0:
            m_ipod->stop();
            m_result = 0;
            break;
        case 1:
            m_ipod->startIpod();
            m_result = 0;
            break;
        default:
            trace.info(sInvalidIpod, value);
            break;
        }
        break;
    case 0x1a0003:
        m_etc->reset();
        m_result = 0;
        break;
    case 0x1a0008:
        m_vics->reset();
        m_result = 0;
        break;
    case 0x1a000c:
        m_ipod->reset();
        m_result = 0;
        break;
    default:
        m_result = 2;
        break;
    }
    switch (m_result) {
    case 4:
        trace.info(sNotReached);
        break;
    case 0:
        trace.info(sSent);
        break;
    default:
        trace.info(sInvalidKey, key);
        break;
    }
    m_stub->responseWriteInt(1, key, m_result);
}
