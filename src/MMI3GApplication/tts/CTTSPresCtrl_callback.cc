/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/telephony */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 */

#include "CTTSPresCtrl.h"

extern const CHBTraceInfo d_09d07e90 __asm__("d_09d07e90");
extern const CHBTraceInfo d_09d07e84 __asm__("d_09d07e84");
extern const char s_0970f8dc[] __asm__("s_0970f8dc");
extern const char s_0970f900[] __asm__("s_0970f900");
extern const char s_0970f92c[] __asm__("s_0970f92c");
extern const char s_0970f930[] __asm__("s_0970f930");
extern const char s_09711248[] __asm__("s_09711248");
extern const char s_09711268[] __asm__("s_09711268");

int CTTSPresCtrl::singleSpeakCallback()
{
    CHBTrace trace(&d_09d07e90);
    trace.info(s_0970f8dc);
    if (!s_instance || s_instance->m_consumer.getDevice()->m_connectionValidity != TTS_DATA_VALID
        || s_instance->m_consumer.getDevice()->getConnectionState() != TTS_CONNECTED) {
        trace.error(s_0970f900);
        return 0;
    }
    s_instance->singleSpeak(s_0970f92c, s_0970f930);
    return 1;
}

int CTTSPresCtrl::addJobsCallback()
{
    CHBTrace trace(&d_09d07e84);
    trace.info(s_09711248);
    if (!s_instance || s_instance->m_consumer.getDevice()->m_connectionValidity != TTS_DATA_VALID
        || s_instance->m_consumer.getDevice()->getConnectionState() != TTS_CONNECTED) {
        trace.error(s_09711268);
        return 0;
    }
    s_instance->addJobs();
    return 1;
}
