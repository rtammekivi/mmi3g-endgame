/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV16CGMapHydraClient=0x09a13584 _ZN16CGMapHydraClientC1Ev=0x093492a4 _ZN18CGHydraRequestListC2Ei=0x08072908 */
#include "CGMapHydraClient.h"

CGMapHydraClient::CGMapHydraClient() : m_connection(0), m_state(0), m_requests(5), m_thread(hbThreadId())
{
    connect();
}
