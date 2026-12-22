/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CIOCPresCtrlVersions.h"

extern const CHBTraceInfo traceReadString __asm__("d_09d03f94");
extern const char textReadString[] __asm__("s_096cb2e8");
extern const char textInvalid[] __asm__("s_096cb320");
extern const char textBootloader[] __asm__("s_096cb330");
extern const char textModeValid[] __asm__("s_096cb34c");
extern const char textModeActive[] __asm__("s_096cb35c");
extern const char textVersionValid[] __asm__("s_096cb36c");
extern const char textVersion[] __asm__("s_096cb380");
extern const char textSeparator[] __asm__("s_096cb3b0");
extern const char textVersionInvalid[] __asm__("s_096cb3b4");
extern const char textModeInactive[] __asm__("s_096cb3c8");
extern const char textSend[] __asm__("s_096cb3d8");
extern const char textNotConnected[] __asm__("s_096cb3e0");
extern const char textModeInvalid[] __asm__("s_096cb430");
extern const char textNotAvailable[] __asm__("s_096cb478");
extern const char textWrongKey[] __asm__("s_096cb48c");

void CIOCPresCtrlBootloaderIOC::requestReadString(const long long &key)
{
    CHBTrace trace(&traceReadString);
    trace.info(textReadString, key);
    m_state = 0;
    CHBString text(textInvalid);
    char buffer[12];
    switch (key) {
    case 2:
        trace.info(textBootloader);
        if (m_status->modeState() == 2) {
            trace.info(textModeValid);
            int result = 0;
            m_state = m_status->modeState();
            if (m_status->mode()) {
                trace.info(textModeActive);
                if (m_status->versionState() == 2) {
                    trace.info(textVersionValid);
                    m_state = m_status->versionState();
                    unsigned version = m_status->version();
                    unsigned char high = version;
                    unsigned char low = static_cast<unsigned short>(version) >> 8;
                    trace.info(textVersion, high, low, m_state);
                    text.truncate(0);
                    text.append(formatNumber(high, buffer, 10));
                    text.append(textSeparator);
                    text.append(formatNumber(low, buffer, 10));
                } else {
                    trace.info(textVersionInvalid);
                    result = 4;
                }
                m_stub->responseReadString(3, key, text, result);
            } else if (m_connected) {
                trace.info(textModeInactive);
                if (m_requests.isEmpty()) {
                    trace.info(textSend);
                    m_device->access()->send(1);
                }
                m_requests.addText();
            } else {
                trace.warning(textNotConnected);
                m_stub->responseReadInt(3, key, 0, 6);
            }
        } else {
            trace.warning(textModeInvalid);
            m_stub->responseReadString(3, key, textNotAvailable, 4);
        }
        break;
    default:
        trace.info(textWrongKey);
        m_stub->responseReadString(3, key, text, 2);
        break;
    }
}
