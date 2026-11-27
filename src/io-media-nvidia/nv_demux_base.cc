/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= */
/* asmtree-syms: fprintf=0x0804557c _Stderr=0x08380678 _ZdlPv=0x08045420 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
extern const char nv_rc_expr[] __asm__("s_082aff28");
extern const char nv_rc_fmt[] __asm__("s_082aff4c");
extern const char nv_rc_file[] __asm__("s_082aff6c");
extern const char demux_base_name[] __asm__("s_082aff8c");
#include "nv_demux_base.h"

__asm__(".set _ZTV11INvRefCount, 0x082a6894");
__asm__(".set _ZTV10CDemuxBase, 0x082afe54 - 24");
__asm__(".set _ZTT10CDemuxBase, 0x082afef0");
__asm__(".set _Z16NvThreadPriorityi, FUN_080a2900");
__asm__(".set _ZN9CNvThreadC2EPKcii, FUN_08166c80");
__asm__(".set _ZN9CNvThreadD2Ev, FUN_08167780");
__asm__(".set _ZN9CNvThread6CreateEi, FUN_08167fa0");
__asm__(".set _ZN9CNvThread4StopEv, FUN_081680e0");
__asm__(".set _ZN11CFrameQueueC1Ei, FUN_080f7b80");
__asm__(".set _ZN11CFrameQueueD1Ev, FUN_080f7ce0");
__asm__(".global FUN_080f6be0\n.set FUN_080f6be0, _ZN10CDemuxBaseC2Ev");
__asm__(".global FUN_080f6de0\n.set FUN_080f6de0, _ZN10CDemuxBaseC1Ev");
__asm__(".global FUN_080f6fe0\n.set FUN_080f6fe0, _ZN10CDemuxBaseD2Ev");
__asm__(".global FUN_080f71c0\n.set FUN_080f71c0, _ZN10CDemuxBaseD1Ev");
__asm__(".global FUN_080f73a0\n.set FUN_080f73a0, _ZN10CDemuxBaseD0Ev");

CDemuxBase::CDemuxBase() : CNvThread(demux_base_name, NvThreadPriority(4), 0), m_speed(1.0f), m_state(0), m_queue(8)
{
    CNvThread::Create(0);
}

CDemuxBase::~CDemuxBase()
{
    CNvThread::Stop();
}
