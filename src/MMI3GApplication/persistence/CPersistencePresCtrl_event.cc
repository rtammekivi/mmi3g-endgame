/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CPersistenceDataC1Ev=0x0835cd10 _ZN16CPersistenceDataD1Ev=0x0835cd58 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CPersistencePresCtrl.h"

extern const CHBTraceInfo traceEvent __asm__("d_09d02e7c");
extern const char textFailed[] __asm__("s_096b1cb0");
extern const char textValidLanguages[] __asm__("s_096b1d08");
extern const char textInvalidLanguages[] __asm__("s_096b1d3c");
extern const char textRequestRegion[] __asm__("s_096b1d70");
extern const char textRegion[] __asm__("s_096b1dc4");
extern const char languagesUs[] __asm__("s_096b1dd8");
extern const char languagesAsia[] __asm__("s_096b1de8");
extern const char languagesJapan[] __asm__("s_096b1e00");
extern const char languagesEurope[] __asm__("s_096b1e0c");

void CPersistencePresCtrl::processEvent(const CPersistenceNotification *event)
{
    CHBTrace trace(&traceEvent);
    if (event->m_result != 0x200) {
        trace.error(textFailed);
        return;
    }
    switch (event->m_id) {
    case 0x80000003:
        if (m_languagesRequested == 1 && m_persistence->key() == 0x14002b) {
            if (m_persistence->result() == 0) {
                trace.info(textValidLanguages);
                CPersistenceData data;
                CHBString languages;
                data = m_persistence->data();
                data.at(data.at(0) * 5 + 1) = 0;
                languages = &data.at(1);
                responseVisibleSystemLanguages(languages);
                m_languagesRequested = 0;
            } else {
                trace.info(textInvalidLanguages);
                trace.info(textRequestRegion);
                ioc()->requestReadInt(0x11000f);
                m_regionRequested = 1;
                m_languagesRequested = 0;
            }
        }
        break;
    case 0x80000001:
        if (m_regionRequested == 1 && m_persistence->key() == 0x11000f) {
            if (m_persistence->result() == 0) {
                if (trace.isEnabled(64))
                    trace.debug(textRegion, m_persistence->intValue());
                switch (m_persistence->intValue()) {
                case 2:
                    responseVisibleSystemLanguages(CHBString(languagesUs));
                    m_regionRequested = 0;
                    break;
                case 3:
                case 5:
                    responseVisibleSystemLanguages(CHBString(languagesAsia));
                    m_regionRequested = 0;
                    break;
                case 4:
                    responseVisibleSystemLanguages(CHBString(languagesJapan));
                    m_regionRequested = 0;
                    break;
                default:
                    responseVisibleSystemLanguages(CHBString(languagesEurope));
                    m_regionRequested = 0;
                    break;
                }
            } else {
                responseVisibleSystemLanguages(CHBString(languagesEurope));
                m_regionRequested = 0;
            }
        }
        break;
    }
}
