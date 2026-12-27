/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: atexit=0x0804bfac __tcf_0=0x08cbca14 _ZN20CGdbConvRoutePointerC1Ev=0x08c901b4 _ZN18CHeapObjectPointerD2Ev=0x08cc48ec _ZGVZNK12CGdbRawRoute12getConvRouteEtE7s_empty=0x09d0aff8 _ZZNK12CGdbRawRoute12getConvRouteEtE7s_empty=0x09d0b000 */
#include "CGdbRawRoute.h"
#include "CGnTrace.h"

extern const CGnTraceContext traceGetConvRoute __asm__("d_09823498");
extern const char s_mConvRoutesLevelIndexMNumberOfLevels[] __asm__("s_098233c0");
extern const char s_levelIndexInvalid[] __asm__("s_098233ec");

const CGdbConvRoutePointer &CGdbRawRoute::getConvRoute(unsigned short levelIndex) const
{
    CGnTraceScope trace(&traceGetConvRoute);
    if (m_convRoutes && levelIndex < m_numberOfLevels)
        return m_convRoutes[levelIndex];
    if (!(m_convRoutes && levelIndex < m_numberOfLevels))
        GN_ASSERT(&traceGetConvRoute, GnError, 542, s_mConvRoutesLevelIndexMNumberOfLevels, (s_levelIndexInvalid));
    static CGdbConvRoutePointer s_empty;
    return s_empty;
}
