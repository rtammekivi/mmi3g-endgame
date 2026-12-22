/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN10CSwdlTimerC1EP17CSwdlTimerHandlerRK9CHBString=0x086ed008 _ZN17CSwdlTimerHandlerC2Ev=0x0808581c _ZN19CASWDLScriptManagerC1Ev=0x0863985c _ZN7CHBListI11CSwdlScriptEC1Ev=0x08638e2c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZTV19CASWDLScriptManager=0x095aef18 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CASWDLScriptManager.h"

extern const char sSWDLScriptMgr[] __asm__("s_095af15c");

CASWDLScriptManager::CASWDLScriptManager() : m_pre(0), m_all(0), m_index(-1), m_timer(this, CHBString(sSWDLScriptMgr))
{
}
