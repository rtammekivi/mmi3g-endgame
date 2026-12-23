/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14CGTmcEventListC1Ei=0x0806b5d4 _ZN12CGTmcMessageC1ERK11CGTmcTileIdPKtiii=0x09349b4c _ZN16CGTmcMessageHeadC1Ev=0x09349948 _ZN15CGTmcMessageKeyC1Ev=0x0934c668 */
#include "CGTmcMessage.h"

CGTmcMessageHead::CGTmcMessageHead()
    : m_time(0), m_event(0), m_direction(0), m_extent(0), m_kind(0)
{
}

CGTmcMessage::CGTmcMessage(const CGTmcTileId &tile, const unsigned short *events, int count, int start, int end)
    : m_tile(tile), m_event(0), m_events(count), m_start(start), m_end(end)
{
    int hasEvents = count > 0 && events != 0;
    if (hasEvents) {
        m_event = *events;
        m_events.insert(0, count, events);
    }
}

CGTmcMessageKey::CGTmcMessageKey() : m_event(0), m_direction(0), m_extent(0), m_kind(0), m_time(0)
{
}

CGTmcMessageEntry &CGTmcMessageEntry::operator=(const CGTmcMessageEntry &other)
{
    if (this != &other) {
        m_kind = other.m_kind;
        m_message = other.m_message;
    }
    return *this;
}
