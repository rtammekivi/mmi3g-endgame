/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= -nopad */
/* asmtree-syms: _ZdaPv=0x08045984 _ZdlPv=0x08045420 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include "media_video_dsp.h"

struct CMediaVideoWmvDsp : CDspMediaVideoBase {
    CMediaVideoWmvDsp();
    virtual ~CMediaVideoWmvDsp();
    char pad[0x8c8];
    unsigned char *m_buf;
    int m_x;
};

extern const char wmv_name[] __asm__("s_082aad48");
extern const char wmv_tag[] __asm__("s_082aad54");

__asm__(".set _ZN18CDspMediaVideoBaseC2EPKcS1_, FUN_080d1d40");
__asm__(".set _ZN18CDspMediaVideoBaseD2Ev, FUN_080d2660");
__asm__(".set _ZTV11INvRefCount, 0x082a6894");
__asm__(".set _ZTV17CMediaVideoWmvDsp, 0x082aaa2c");
__asm__(".set _ZTT17CMediaVideoWmvDsp, 0x082aab90");
__asm__(".global FUN_080d3f40\n.set FUN_080d3f40, _ZN17CMediaVideoWmvDspC2Ev");
__asm__(".global FUN_080d4060\n.set FUN_080d4060, _ZN17CMediaVideoWmvDspC1Ev");
__asm__(".global FUN_080d4160\n.set FUN_080d4160, _ZN17CMediaVideoWmvDspD2Ev");
__asm__(".global FUN_080d4280\n.set FUN_080d4280, _ZN17CMediaVideoWmvDspD1Ev");
__asm__(".global FUN_080d43a0\n.set FUN_080d43a0, _ZN17CMediaVideoWmvDspD0Ev");

CMediaVideoWmvDsp::CMediaVideoWmvDsp() : CDspMediaVideoBase(wmv_name, wmv_tag), m_buf(0), m_x(0)
{
}

CMediaVideoWmvDsp::~CMediaVideoWmvDsp()
{
    delete[] m_buf;
    m_buf = 0;
}
