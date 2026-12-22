/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CMmeEventC1ERKS_=0x083e3394 _ZTV9CMmeEvent=0x094fdb44 memcpy=0x08049910 _ZN16CMmeEventMessageC1ERK9CMmeEvent=0x083d43fc */
#include "CMmeEvent.h"

CMmeEvent::CMmeEvent(const CMmeEvent &other)
    : m_type(other.m_type)
{
    m_raw = other.m_raw;
    m_states = other.m_states;
    m_stateCount = other.m_stateCount;
}

CMmeEventMessage *createMmeEventMessage(const CMmeEvent &event)
{
    return new CMmeEventMessage(event);
}
