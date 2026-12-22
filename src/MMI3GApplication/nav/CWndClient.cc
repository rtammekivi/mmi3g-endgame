/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV10CWndClient=0x0957a808 _ZN10CWndClientC1Ev=0x085ab740 _ZN10CWndClientD0Ev=0x085ab81c _ZN10CWndClientD1Ev=0x085ab7b4 _ZN13CHBRefCountedC2Ev=0x08075388 _ZN13CHBRefCountedD2Ev=0x080753b4 _ZN18CTmcWndServiceBaseC2Ev=0x08d5e388 _ZN18CTmcWndServiceBaseD2Ev=0x08d5e3b4 _ZN16CTmcWndReplyBaseC2Ev=0x090717e8 _ZN16CTmcWndReplyBaseD2Ev=0x09071814 _ZdlPv=0x0807e414 */
#include "CWndClient.h"

CWndClient::CWndClient() : m_windowId(0), m_busy(0), m_windowSize(0)
{
}

CWndClient::~CWndClient()
{
}
