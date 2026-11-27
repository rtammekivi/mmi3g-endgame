/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CGMmeExploreImpl.h"

void CGMmeExploreImpl::notifyEvent(const CGMmeZoneNotifyEvent *ev)
{
    const CEventPayload &p = ev->payload();
    switch (p.type()) {
    case 12:
        m_stub.browseEvent(0, p.data());
        break;
    case 16:
        m_stub.browseEvent(1, p.data());
        break;
    }
}
