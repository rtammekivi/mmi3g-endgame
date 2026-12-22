/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CPersistenceDataC1Ev=0x0835cd10 _ZN16CPersistenceDataD1Ev=0x0835cd58 atexit=0x0804bfac memcpy=0x08049910 _ZN9CHBStringD1Ev=0x08077774 __tcf_0=0x0891fe90 __tcf_1=0x0891fa80 _ZGVZN35CEngineeringAccessTunerAnnouncement17requestReadBufferERKxE6buffer=0x09d04238 _ZZN35CEngineeringAccessTunerAnnouncement17requestReadBufferERKxE6buffer=0x09d04244 _ZGVZN35CEngineeringAccessTunerAnnouncement17requestReadBufferERKxE4text=0x09d04230 _ZZN35CEngineeringAccessTunerAnnouncement17requestReadBufferERKxE4text=0x09d04254 */
#include "CEngineeringAccess.h"

struct SAnnouncementNames {
    const char *m_text[13];
};

extern const SAnnouncementNames announcementNames __asm__("s_096ce2fc");
extern const char *unknownKeyText __asm__("d_09a50340");
extern const CHBTraceInfo tiTunerReadBuffer __asm__("d_09d041f8");
extern const char sReadBuffer[] __asm__("s_096ce330");

void CEngineeringAccessTunerAnnouncement::requestReadBuffer(const long long &key)
{
    CHBTrace trace(&tiTunerReadBuffer);
    static CPersistenceData buffer;
    static CHBString text;
    buffer.resize(0, 0);
    text.truncate(0);
    m_result = 0;
    if (m_tuner) {
        switch (key) {
        case 0x1f0000: {
            SAnnouncementNames names = announcementNames;
            CTunerAnnouncement *tuner = m_tuner;
            m_value = tuner->m_maskStatus;
            unsigned short mask = tuner->activeMask();
            m_value = tuner->m_typeStatus;
            unsigned type = tuner->type();
            for (unsigned i = 0; i <= 12; i++) {
                buffer.appendText(names.m_text[i]);
                buffer.appendByte((mask & (1 << i)) > 0);
                buffer.appendByte(type - 1 == i);
            }
            buffer.terminate();
            break;
        }
        default:
            trace.warning(sReadBuffer, unknownKeyText);
            m_result = 2;
            break;
        }
    } else {
        m_result = 6;
    }
    m_stub->responseReadBuffer(1, key, buffer, m_result);
}
