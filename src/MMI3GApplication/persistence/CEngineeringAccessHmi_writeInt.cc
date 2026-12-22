/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CEngineeringAccess.h"

extern const CHBTraceInfo tiHmiWriteInt __asm__("d_09d042ac");
extern const char sWriteInt[] __asm__("s_096ceb28");

void CEngineeringAccessHmi::requestWriteInt(const long long &key, const int &value)
{
    CHBTrace trace(&tiHmiWriteInt);
    trace.info(sWriteInt, key);
    m_result = 4;
    switch (key) {
    case 0x1d0000:
        m_diagnosis->setPopupLock(value != 1);
        m_result = 0;
        m_stub->responseWriteInt(1, key, m_result);
        break;
    case 0x1d0001:
        m_diagnosis->setMenuTimeout(value);
        m_result = 0;
        m_stub->responseWriteInt(1, key, m_result);
        break;
    case 0x1d0002:
        m_diagnosis->storeMenuTimeout(this, value);
        break;
    case 0x1d0003:
        m_diagnosis->setTrafficProgram(value);
        m_result = 0;
        m_stub->responseWriteInt(1, key, m_result);
        break;
    case 0x1d0004:
        m_diagnosis->storeTrafficProgram(this, value);
        break;
    case 0x1d0005:
        m_diagnosis->setEngineeringMenu(value);
        m_result = 0;
        m_stub->responseWriteInt(1, key, m_result);
        break;
    case 0x1d0006:
        m_diagnosis->storeEngineeringMenu(this, value);
        break;
    case 0x1d0007:
        m_diagnosis->setLanguagePopup(value);
        m_result = 0;
        m_stub->responseWriteInt(1, key, m_result);
        break;
    case 0x1d0008:
        m_diagnosis->storeLanguagePopup(this, value);
        break;
    case 0x1d0009:
        m_diagnosis->setScreen(value);
        m_result = 0;
        m_stub->responseWriteInt(1, key, m_result);
        break;
    case 0x1d000a:
        m_diagnosis->setBrightness(value);
        m_result = 0;
        m_stub->responseWriteInt(1, key, m_result);
        break;
    case 0x1d000b:
        m_diagnosis->setKey(value);
        m_result = 0;
        m_stub->responseWriteInt(1, key, m_result);
        break;
    case 0x1d000c:
        m_diagnosis->setSkin(value);
        m_result = 0;
        m_stub->responseWriteInt(1, key, m_result);
        break;
    default:
        m_result = 2;
        break;
    }
}
