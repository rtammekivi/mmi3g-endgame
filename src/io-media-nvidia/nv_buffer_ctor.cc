/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= */
/* asmtree-syms: _Znaj=0x08044fdc __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
__asm__(".set _ZN8CNvMutexC1Ev, FUN_08165320\n"
        ".set _ZN8CNvMutexD1Ev, FUN_08165400\n"
        ".set _ZTV13INvBaseObject, 0x082b820c\n"
        ".set _ZTV13CNvBaseObject, 0x082b81cc\n"
        ".set _ZTV9CNvBuffer, 0x082b8090\n"
        ".set _ZTT9CNvBuffer, 0x082b8104\n"
        ".global FUN_0817e9a0\n.set FUN_0817e9a0, _ZN9CNvBufferC2EjPv\n"
        ".global FUN_0817eb60\n.set FUN_0817eb60, _ZN9CNvBufferC1EjPv");

#include "nv_buffer.h"

CNvBuffer::CNvBuffer(unsigned n, void *sem)
    : x4(n), off(0), buf(0), x16(0), size(0), time(0), flag(0), x36(0), x40(0), rc(sem)
{
    buf = new unsigned char[n];
}
