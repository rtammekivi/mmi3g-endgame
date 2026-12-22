/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
#include "CHRINode.h"
#include "navTrace.h"

extern const char s_sendPrefix[] __asm__("s_0941f868");
extern const char s_sendSuffix[] __asm__("s_0941f888");
extern const char s_sendStatus[] __asm__("s_0941f88c");

class CNavClientMsg {
public:
    void sendRouteHandle(const SPackedSegmentId &id, int handle, int changes) __asm__("FUN_08208fdc");
    void sendChange(const SPackedSegmentId &id, int changes, int distance, int expansion) __asm__("FUN_08208e4c");
};

CNavClientMsg *navClientMsg() __asm__("FUN_08208448");

int CHRINode::find(const CHRISegmentId &id)
{
    int found = 0;
    if (isValid()) {
        if (id.equals(m_id))
            found = (int)this;
        else
            found = findChild(id);
    }
    return found;
}

void CHRINode::sendChangeStatus(const CHRIChangeStatus &status)
{
    int handle = routeHandle();
    changed();
    m_id.trace(hriInfo, s_sendPrefix, s_sendSuffix);
    navTrace(hriInfo, s_sendStatus, (unsigned char)status.m_changes, status.m_distance, expansion(), handle);
    CNavClientMsg *client = navClientMsg();
    SPackedSegmentId packed;
    m_id.pack(&packed);
    client->sendRouteHandle(packed, handle, (unsigned char)status.m_changes);
    client->sendChange(packed, (unsigned char)status.m_changes, status.m_distance, expansion());
    isTreeChanged = 1;
}

int CHRINode::check()
{
    int isChanged = 0;
    if (isValid()) {
        CHRIChangeStatus status = changeStatus();
        if (status.m_changes) {
            sendChangeStatus(status);
            isChanged = 1;
        } else {
            isChanged = checkChildren();
        }
    }
    return isChanged;
}
