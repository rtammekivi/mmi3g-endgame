/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CPersistenceDataC1Ev=0x0835cd10 _ZN16CPersistenceDataD1Ev=0x0835cd58 */
#include "CIOCPresCtrlVersions.h"

extern const CHBTraceInfo traceReadBuffer __asm__("d_09d040f0");
extern const char textReadBuffer[] __asm__("s_096ccccc");
extern const char textModeOn[] __asm__("s_096ccd08");
extern const char textVersion[] __asm__("s_096ccd48");
extern const char textNotConnected[] __asm__("s_096ccd9c");
extern const char textUnknownMode[] __asm__("s_096ccde8");
extern const char textWrongKey[] __asm__("s_096cce34");

void CIOCPresCtrlHWVersionMU::requestReadBuffer(const long long &key)
{
    CHBTrace trace(&traceReadBuffer);
    trace.info(textReadBuffer, key);
    switch (key) {
    case 3:
    case 18:
        switch (m_mode) {
        case MODE_ON: {
            trace.warning(textModeOn);
            CPersistenceData data;
            if (key == 18) {
                data.append(m_sample);
                data.append(m_variant >> 8);
                data.append(m_variant);
            } else {
                data.appendByte(m_sample);
                data.appendNumber(m_variant);
                data.terminate();
            }
            trace.warning(textVersion, m_sample, m_variant);
            m_stub->responseReadBuffer(3, key, data, 0);
            break;
        }
        case MODE_OFF:
        case MODE_ENDING:
            if (m_connected) {
                if (m_requests.isEmpty())
                    m_device->access()->send(1);
                if (key == 18)
                    m_requests.addVector();
                else
                    m_requests.addTable();
            } else {
                trace.warning(textNotConnected);
                CPersistenceData data;
                m_stub->responseReadBuffer(3, key, data, 6);
            }
            break;
        default:
            trace.warning(textUnknownMode);
            break;
        }
        break;
    default: {
        CPersistenceData data;
        trace.info(textWrongKey);
        m_stub->responseReadBuffer(3, key, data, 2);
        break;
    }
    }
}
