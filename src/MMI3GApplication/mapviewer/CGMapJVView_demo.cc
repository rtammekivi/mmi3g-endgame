/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 atexit=0x0804bfac __tcf_0=0x080c09a0 _ZZN11CGMapJVView12setDemoIndexEiE9demoFiles=0x09a6c6c0 _ZGVZN11CGMapJVView12setDemoIndexEiE9demoFiles=0x09a6c6b8 */
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CGMapJVView.h"

extern unsigned char demoFile __asm__("d_09a318fc");
extern const char s_exitRightForkLeft[] __asm__("s_093e182c");
extern const char s_doubleExitRightWithSide[] __asm__("s_093e1844");
extern const char s_serviceRight[] __asm__("s_093e1860");
extern const char s_exitRight[] __asm__("s_093e1870");
extern const char s_fork2LeftB[] __asm__("s_093e1880");
extern const char s_doubleExitRight[] __asm__("s_093e1890");
extern const char s_exitRight4[] __asm__("s_093e18a4");
extern const char s_follow[] __asm__("s_093e18b4");
extern const char s_doubleExitRightWithLanes[] __asm__("s_093e18c0");
extern const char s_serviceWithSide[] __asm__("s_093e18dc");
extern const char s_exitRight5[] __asm__("s_093e18f0");
extern const char s_exitRight2[] __asm__("s_093e1900");
extern const char s_exitRight3[] __asm__("s_093e1910");
extern const char s_tunnelProblem[] __asm__("s_093e1920");
extern const char s_forkRight[] __asm__("s_093e1934");

void CGMapJVView::setDemoIndex(int index)
{
    m_demoIndex = index;
    if (index < 0)
        return;
    static CHBString demoFiles[] = {
        s_exitRightForkLeft, s_doubleExitRightWithSide, s_serviceRight, s_exitRight, s_fork2LeftB,
        s_doubleExitRight, s_exitRight4, s_follow, s_doubleExitRightWithLanes, s_serviceWithSide,
        s_exitRight5, s_exitRight2, s_exitRight3, s_tunnelProblem, s_forkRight
    };
    loadDemo(demoFiles[demoFile]);
    if (++demoFile > 14)
        demoFile = 0;
    if (m_actualAppearances[0].count() > 0 && m_renderer)
        m_renderer->setAppearance(m_actualAppearances[0]);
    if (m_renderer)
        m_renderer->setManeuver(125, 1, 140, 1);
}
