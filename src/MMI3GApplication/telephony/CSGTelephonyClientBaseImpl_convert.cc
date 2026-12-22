/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

#include "CSGTelephonyClientBaseImpl.h"

extern const CHBTraceInfo d_09d070d4 __asm__("d_09d070d4");
extern const char s_09704814[] __asm__("s_09704814");
extern const char s_09704874[] __asm__("s_09704874");
extern const char s_097048d4[] __asm__("s_097048d4");
extern const char s_09704928[] __asm__("s_09704928");
extern const char s_09704974[] __asm__("s_09704974");
extern const CHBTraceInfo d_09d070e0 __asm__("d_09d070e0");
extern const char s_09704a30[] __asm__("s_09704a30");
extern const char s_09704a88[] __asm__("s_09704a88");
extern const char s_09704aec[] __asm__("s_09704aec");
extern const char s_09704b50[] __asm__("s_09704b50");
extern const char s_09704bb4[] __asm__("s_09704bb4");
extern const char s_09704c14[] __asm__("s_09704c14");
extern const char s_09704c78[] __asm__("s_09704c78");
extern const char s_09704ce4[] __asm__("s_09704ce4");
extern const char s_09704d44[] __asm__("s_09704d44");

int CSGTelephonyClientBaseImpl::convertError(int error)
{
    CHBTrace trace(&d_09d070d4);
    int result;
    switch (error) {
    case 0x205:
        trace.info(s_09704814);
        result = 6;
        break;
    case 0x204:
        trace.info(s_09704874);
        result = 6;
        break;
    case 0x201:
        trace.info(s_097048d4);
        result = 0;
        break;
    default:
        trace.error(s_09704928, error);
        result = 4;
        break;
    }
    if (m_phone->getDeviceInfo().m_type == DEVICE_HFP && result) {
        result = 2;
        trace.info(s_09704974);
    }
    return result;
}

int CSGTelephonyClientBaseImpl::convertResult(unsigned status)
{
    CHBTrace trace(&d_09d070e0);
    int result = 4;
    switch (status) {
    case 0:
        trace.info(s_09704a30);
        result = 0;
        break;
    case 1:
        trace.info(s_09704a88);
        result = 2;
        break;
    case 2:
        trace.info(s_09704aec);
        result = 8;
        break;
    case 3:
        trace.info(s_09704b50);
        result = 5;
        break;
    case 4:
        trace.info(s_09704bb4);
        result = 5;
        break;
    case 5:
        trace.info(s_09704c14);
        result = 3;
        break;
    case 6:
        trace.info(s_09704c78);
        result = 7;
        break;
    case 7:
        trace.info(s_09704ce4);
        result = 13;
        break;
    case 8:
        trace.info(s_09704d44);
        result = 4;
        break;
    }
    if (m_phone->getDeviceInfo().m_type == DEVICE_HFP && result) {
        result = 2;
        trace.info(s_09704974);
    }
    return result;
}
