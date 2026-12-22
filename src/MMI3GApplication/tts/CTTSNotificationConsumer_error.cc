/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/telephony */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

#include "CTTSPresCtrl.h"

extern const char ttsConsumerFile[] __asm__("s_097120bc");
extern const CHBTraceInfo d_09d07f14 __asm__("d_09d07f14");
extern const char s_0971210c[] __asm__("s_0971210c");
extern const char s_09712134[] __asm__("s_09712134");
extern const char s_09712150[] __asm__("s_09712150");
extern const char s_09712178[] __asm__("s_09712178");
extern const char s_09712194[] __asm__("s_09712194");
extern const char s_097121c0[] __asm__("s_097121c0");
extern const char s_097121dc[] __asm__("s_097121dc");

void CTTSNotificationConsumer::processError(int result, int id)
{
    CHBTrace trace(&d_09d07f14);
    switch (result) {
    case RESULT_REQUEST_BUSY:
        trace.error(s_0971210c, id);
        hbFatal(263, ttsConsumerFile, s_09712134);
        break;
    case RESULT_REQUEST_ERROR:
        trace.error(s_09712150, id);
        hbFatal(268, ttsConsumerFile, s_09712178);
        break;
    case RESULT_INVALID:
        trace.error(s_09712194, id);
        hbFatal(274, ttsConsumerFile, s_097121c0);
        break;
    default:
        trace.error(s_097121dc);
        hbFatal(279, ttsConsumerFile, s_097121dc);
        break;
    }
    m_presCtrl->sendResponse(TTSRES_ERROR);
}
