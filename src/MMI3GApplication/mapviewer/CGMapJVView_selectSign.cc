/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN20CGManeuverAppearanceC1Ev=0x08340e70 _ZN20CGManeuverAppearanceD1Ev=0x08052a70 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CGArrayReader.h"
#include "CGMapJVView.h"
#include "CHBTrace.h"

template <> const CGMapJVSign &CHBList<CGMapJVSign>::operator[](int index) const __asm__("FUN_080c0d7c");

extern const CHBTraceInfo traceSelectSign __asm__("d_09a6c664");
extern const char s_maneuver[] __asm__("s_093e14f4");

static inline bool isSame(unsigned short left, unsigned short right)
{
    return (unsigned char)left == (unsigned char)right;
}

void CGMapJVView::selectSign(unsigned short maneuver)
{
    CHBTrace trace(&traceSelectSign);
    trace.info(s_maneuver, maneuver);
    int i;
    const CGManeuverAppearance *sign;
    const CHBList<CGMapJVSign> &signs = m_signs;
    for (i = 0, sign = 0; i < signs.count(); i++) {
        if ((unsigned char)signs[i].m_maneuver == (unsigned char)maneuver) {
            sign = &signs[i].m_appearance;
            break;
        }
    }
    const CGManeuverAppearance *appearance = sign;
    if ((unsigned char)maneuver != (unsigned char)m_appearance.m_maneuver)
        m_appearance.m_maneuver = 0;
    if (!appearance && m_appearance.m_maneuver && isSame(m_appearance.m_maneuver, maneuver))
        appearance = &m_appearance;
    if (appearance)
        m_appearance = *appearance;
    if (m_renderer) {
        if (appearance) {
            m_renderer->setAppearance(*appearance);
        } else {
            CGManeuverAppearance empty;
            m_renderer->setAppearance(empty);
        }
    }
}
