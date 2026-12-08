/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZN9Q08365d14D1Ev=0x08365cf4 _ZN9C08365d14D1Ev=0x08365db4 _ZN9C08365d14D0Ev=0x08365d14 _ZTV9C08365d14=0x09494688 */
#include "CHBTrace.h"
#include "C08365d14.h"

extern const CHBTraceInfo t08365d14 __asm__("d_09cd9120");

C08365d14::~C08365d14()
{
    CHBTrace trace(&t08365d14);
    delete m_p24;
    delete m_p28;
    delete m_p32;
    delete m_p44;
    delete m_p48;
    m_52 = 0;
    m_56 = 0;
    m_60 = 0;
}
