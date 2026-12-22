/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN12CSwdlMessageC2Ev=0x08075b40 _ZTV17CSwdlEventMessage=0x095a5950 _ZTV15CSwdlMessageKey=0x095c5788 _ZN17CSwdlEventMessageC1ERK15CSwdlMessageKey=0x086149b0 */
#include "CSwdlEventMessage.h"

CSwdlEventMessage::CSwdlEventMessage(const CSwdlMessageKey &key) : m_key(key)
{
}
