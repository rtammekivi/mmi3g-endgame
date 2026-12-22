/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN16CHRIChangeStatusC1Ev=0x08218f4c _ZN13CHRISegmentIdC1Ev=0x08213d3c */
#include "CHRINode.h"
#include "CGrmNotifications.h"
#include "navTrace.h"

extern const char s_mrdUpdate[] __asm__("s_0941eff0");
extern const char s_changeStatusId[] __asm__("s_0941f03c");
extern const char s_empty[] __asm__("s_0941ed3c");
extern const char s_mrdDelete[] __asm__("s_0941f050");
extern const char s_hriUpdate[] __asm__("s_0941f0a0");
extern const char s_hriDelete[] __asm__("s_0941f0ec");
extern const char s_hriReplaced[] __asm__("s_0941f130");
extern const char s_newNotification[] __asm__("s_0941f18c");

class CNavClientMsg {
public:
    void sendRouteHandle(const SPackedSegmentId &id, int handle, int changes) __asm__("FUN_08208fdc");
    void sendChange(const SPackedSegmentId &id, int changes, int distance, int expansion) __asm__("FUN_08208e4c");
};

CNavClientMsg *navClientMsg() __asm__("FUN_08208448");
CGrmNotifications *grmNotifications() __asm__("FUN_08203bb8");

CHRIChangeStatus CHRIGuidedTourSet::changeStatus()
{
    enum { eMaximumDeleted = 10 };

    CHRIChangeStatus result;
    int hriChange;
    int mrdChange;
    if (m_source->isAvailable() && grmNotifications()->fetchTourChanges(&hriChange, &mrdChange)) {
        int handle = routeHandle();
        CNavClientMsg *client = navClientMsg();
        SPackedSegmentId packed;
        changed();
        if (hriChange)
            update();
        if (mrdChange == eChangedWay) {
            navTrace(hriInfo, s_mrdUpdate);
            CHRIChangeStatus status;
            status.set(mrdChange);
            m_id.pack(&packed);
            m_id.trace(hriInfo, s_changeStatusId, s_empty);
            client->sendChange(packed, (unsigned char)status.m_changes, status.m_distance, expansion());
            m_lastId.set(0, m_source->currentTour(), 0, 0, 1, 8, 0);
        } else if (mrdChange == eRemoved) {
            navTrace(hriInfo, s_mrdDelete);
        }
        if (hriChange == eChangedWay) {
            navTrace(hriInfo, s_hriUpdate);
            CHRIChangeStatus status;
            status.set(hriChange);
            m_id.pack(&packed);
            m_id.trace(hriInfo, s_changeStatusId, s_empty);
            client->sendRouteHandle(packed, handle, (unsigned char)status.m_changes);
        }
        if (hriChange == eRemoved) {
            unsigned count = eMaximumDeleted;
            int tours[eMaximumDeleted];
            navTrace(hriInfo, s_hriDelete);
            if (m_source->deletedTours(&count, tours)) {
                if (count == 0) {
                    navTrace(hriInfo, s_hriReplaced);
                    CHRIChangeStatus status;
                    hriChange = eChangedWay;
                    status.set(eChangedWay);
                    m_id.pack(&packed);
                    m_id.trace(hriInfo, s_changeStatusId, s_empty);
                    client->sendRouteHandle(packed, handle, (unsigned char)status.m_changes);
                } else {
                    CHRIChangeStatus status;
                    status.set(eRemoved);
                    for (unsigned i = 0; i < count; i++) {
                        CHRISegmentId id;
                        id.set(0, tours[i], 0, 0, 1, 8, 0);
                        id.pack(&packed);
                        id.trace(hriInfo, s_changeStatusId, s_empty);
                        client->sendRouteHandle(packed, handle, (unsigned char)status.m_changes);
                        if (tours[i] == m_source->currentTour())
                            client->sendChange(packed, (unsigned char)status.m_changes, status.m_distance,
                                               expansion());
                    }
                }
            }
        }
        navTrace(hriInfo, s_newNotification, hriChange, mrdChange);
    }
    return result;
}
