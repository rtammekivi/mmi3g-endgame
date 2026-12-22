/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14CWavePlayEventC1EiRK13SWaveThreadIdh=0x0854b59c */
#include "CHBGWavePlayer.h"

CWavePlayEvent::CWavePlayEvent(int kind, const SWaveThreadId &threadId, unsigned char instanceId)
    : m_kind(kind), m_threadId(threadId), m_instanceId(instanceId)
{
}
