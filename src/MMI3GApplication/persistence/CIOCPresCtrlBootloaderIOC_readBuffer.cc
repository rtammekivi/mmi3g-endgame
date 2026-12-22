/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CPersistenceDataC1Ev=0x0835cd10 _ZN16CPersistenceDataD1Ev=0x0835cd58 */
#include "CIOCPresCtrlVersions.h"

extern const CHBTraceInfo traceReadBuffer __asm__("d_09d03fac");
extern const char textReadBuffer[] __asm__("s_096cb7c8");
extern const char textBootloader[] __asm__("s_096cb330");
extern const char textModeValid[] __asm__("s_096cb34c");
extern const char textModeActive[] __asm__("s_096cb35c");
extern const char textVersionValid[] __asm__("s_096cb36c");
extern const char textVersion[] __asm__("s_096cb380");
extern const char textVersionInvalid[] __asm__("s_096cb804");
extern const char textModeInactive[] __asm__("s_096cb3c8");
extern const char textSend[] __asm__("s_096cb3d8");
extern const char textNotConnected[] __asm__("s_096cb818");
extern const char textModeInvalid[] __asm__("s_096cb868");
extern const char textWrongKey[] __asm__("s_096cb87c");

void CIOCPresCtrlBootloaderIOC::requestReadBuffer(const long long &key)
{
    CHBTrace trace(&traceReadBuffer);
    trace.info(textReadBuffer, key);
    switch (key) {
    case 2:
    case 17:
        trace.info(textBootloader);
        if (m_status->modeState() == 2) {
            trace.info(textModeValid);
            if (m_status->mode()) {
                trace.info(textModeActive);
                CPersistenceData data;
                int result = 0;
                if (m_status->versionState() == 2) {
                    trace.info(textVersionValid);
                    int state = m_status->versionState();
                    unsigned version = m_status->version();
                    unsigned char high = version;
                    unsigned char low = static_cast<unsigned short>(version) >> 8;
                    trace.info(textVersion, high, low, state);
                    switch (key) {
                    case 17:
                        data.append(high);
                        data.append(low);
                        break;
                    default:
                        data.appendByte(high);
                        data.appendByte(low);
                        data.terminate();
                        break;
                    }
                } else {
                    trace.info(textVersionInvalid);
                    result = 4;
                }
                m_stub->responseReadBuffer(3, key, data, result);
            } else if (m_connected) {
                trace.info(textModeInactive);
                if (m_requests.isEmpty()) {
                    trace.info(textSend);
                    m_device->access()->send(1);
                }
                if (key == 17)
                    m_requests.addVector();
                else
                    m_requests.addTable();
            } else {
                trace.warning(textNotConnected);
                m_stub->responseReadInt(3, key, 0, 6);
            }
        } else {
            trace.info(textModeInvalid);
            CPersistenceData data;
            m_stub->responseReadBuffer(3, key, data, 4);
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
