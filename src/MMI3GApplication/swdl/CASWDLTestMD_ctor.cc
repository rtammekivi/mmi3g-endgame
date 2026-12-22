/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN10CSwdlTimerC1EP17CSwdlTimerHandlerRK9CHBString=0x086ed008 _ZN12CASWDLTestMDC1Ev=0x08636664 _ZN17CSwdlStringVectorC1Eii=0x0860f394 _ZN17CSwdlTimerHandlerC2Ev=0x0808581c _ZN18CSGOnOffClientBaseC2EPv=0x08769b10 _ZN24CSPSwdlDevCtrlClientBaseC2EPv=0x086c070c _ZN26CSGMediaDetectorClientBaseC2EPv=0x08fb6ff0 _ZN7CHBListI11CSwdlMediumEC1Ev=0x083d0758 _ZN7CHBListI9CHBStringEC1Ev=0x080642b0 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZTV12CASWDLTestMD=0x095ae620 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CASWDLTestMD.h"

extern int testMDRunning __asm__("d_09a38444");
extern const char sPresCtrl[] __asm__("s_095aeb48");
extern const char sMediaDetector[] __asm__("s_095aeb64");
extern const char sOnOffDevCtrl[] __asm__("s_095aeb74");
extern const char sTimerName[] __asm__("s_095aeb84");

CASWDLTestMD::CASWDLTestMD()
    : CSPSwdlDevCtrlClientBase((void *)sPresCtrl), CSGMediaDetectorClientBase((void *)sMediaDetector),
      CSGOnOffClientBase((void *)sOnOffDevCtrl), m_state(0), m_timer(this, CHBString(sTimerName)), m_78(0),
      m_restarting(0), m_checkMedia(1, 1), m_checkDevices(1, 1), m_checkPhase2Devices(1, 1), m_ignoredLameClients(1, 1),
      m_phase(0), m_counter(0)
{
    testMDRunning = 1;
    CSGMediaDetectorClientBase::request(0xc0000000, 1);
}
