/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: _ZN16CHRIChangeStatusC1Ev=0x08218f4c */
#include "CHRINode.h"
#include "CGrmWayNumberPool.h"
#include "navTrace.h"

extern const char s_notPossible[] __asm__("s_0941eb94");
extern const char s_way[] __asm__("s_0941ebcc");
extern const char s_wayState[] __asm__("s_0941ebd4");

CGrmWayNumberPool *wayNumberPool() __asm__("FUN_082015b8");
void *routeWay(int number) __asm__("FUN_08ecfe04");
void releaseWay(void *way, int option) __asm__("FUN_08ecc294");

CHRIChangeStatus CHRINodeWithWay::changeStatus()
{
    CHRIChangeStatus status;
    if (m_way.isUsed()) {
        if (!m_way.isAvailable()) {
            status.set(eRemoved);
            invalidate();
        } else {
            status.set(eChangedNode);
            status.set(eChangedState);
            status.set(eChangedWay);
            if (!m_way.isExpanded())
                status.set(eChangedExpansion);
        }
    }
    return status;
}

void CHRINodeWithWay::init(const CHRISegmentId &parent, int first, int last, short options)
{
    unsigned short wayOptions = options;
    setParent(parent);
    m_way.set(first, last, wayOptions);
    m_id.assign(&m_way);
    m_isVisible = 1;
}

void CHRINodeWithWay::reset()
{
    m_way.clear();
    m_way.clearDistances();
    ((CHRINode *)this)->changeStatus();
    m_id.assign(&m_way);
    m_isVisible = 1;
}

void CHRINodeWithWay::collectChanges(CHRIChangeStatus &status, int wayId)
{
    if (!wayId) {
        status.set(eChangedState);
    } else {
        status.set(eChangedNode);
        status.set(eChangedState);
        status.set(eChangedWay);
        if (!m_way.isExpanded()) {
            status.set(eChangedExpansion);
            m_way.setExpansion(1);
        } else {
            m_way.setExpansion(0);
        }
        m_way.refresh();
    }
}

int CHRINodeWithWay::deleteWay()
{
    int isDeleted = 0;
    if (m_way.number() > 3) {
        void *way = routeWay(m_way.number());
        if (way) {
            releaseWay(way, 0);
            CGrmWayNumberPool *pool = wayNumberPool();
            pool->release(m_way.number());
            isDeleted = 1;
        }
    } else {
        navTrace(hriError, s_notPossible, m_way.number());
    }
    return isDeleted;
}

int CHRINodeWithWay::removeWay()
{
    int isRemoved = 0;
    if (clearWay()) {
        sendRemoved();
        isRemoved = 1;
    }
    return isRemoved;
}

void CHRINodeWithWay::dump()
{
    if (isValid()) {
        print(s_way);
        navTrace(hriInfo, s_wayState, m_way.wayId(), m_way.state(), m_way.level(), m_way.number(), m_isVisible,
                 m_way.expansion(), m_id.nodeType());
    }
}
