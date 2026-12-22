/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CEngineeringAccess.h"

extern const CHBTraceInfo tiSerialReadInt __asm__("d_09d04324");
extern const char sReadInt[] __asm__("s_096d04a0");
extern const char sNotAvailable[] __asm__("s_096d04e4");
extern const char sAvailable[] __asm__("s_096d0558");
extern const char sInvalidKey[] __asm__("s_096d05b8");

void CEngineeringAccessSerialIfTest::requestReadInt(const long long &key)
{
    CHBTrace trace(&tiSerialReadInt);
    trace.info(sReadInt, key);
    int value = 0;
    m_request.m_value = 0;
    m_result = 4;
    switch (key) {
    case 0x1a0000: {
        m_request.m_value = m_etc->m_status;
        int state = m_etc->value();
        if (m_request.m_value == 2) {
            if (state == 2)
                value = 0;
            else
                value = 1;
            m_result = 0;
        }
        break;
    }
    case 0x1a0005: {
        m_request.m_value = m_vics->m_status;
        int state = m_vics->value();
        if (m_request.m_value == 2) {
            if (state == 2)
                value = 0;
            else
                value = 1;
            m_result = 0;
        }
        break;
    }
    case 0x1a000a: {
        m_request.m_value = m_ipod->m_status;
        int state = m_ipod->value();
        if (m_request.m_value == 2) {
            if (state == 2)
                value = 0;
            else
                value = 1;
            m_result = 0;
        }
        break;
    }
    case 0x1a0004: {
        m_request.m_value = m_etc->m_status;
        int state = m_etc->value();
        if (m_request.m_value == 2) {
            switch (state) {
            case 0:
                value = 0;
                break;
            case 1:
                value = 1;
                break;
            case 2:
                value = 2;
                break;
            }
            m_result = 0;
        }
        break;
    }
    case 0x1a0009: {
        m_request.m_value = m_vics->m_status;
        int state = m_vics->value();
        if (m_request.m_value == 2) {
            switch (state) {
            case 0:
                value = 0;
                break;
            case 1:
                value = 1;
                break;
            case 2:
                value = 2;
                break;
            }
            m_result = 0;
        }
        break;
    }
    case 0x1a000d: {
        m_request.m_value = m_ipod->m_status;
        int state = m_ipod->value();
        if (m_request.m_value == 2) {
            switch (state) {
            case 0:
                value = 0;
                break;
            case 1:
                value = 1;
                break;
            case 2:
                value = 2;
                break;
            }
            m_result = 0;
        }
        break;
    }
    default:
        m_result = 2;
        break;
    }
    switch (m_result) {
    case 4:
        trace.info(sNotAvailable, key, value);
        break;
    case 0:
        trace.info(sAvailable, key, value);
        break;
    default:
        trace.info(sInvalidKey, key);
        break;
    }
    m_stub->responseReadInt(1, key, value, m_result);
}
