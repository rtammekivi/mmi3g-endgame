/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN13CHRIGroupNodeC2Ev=0x08214ba4 _ZN13CHRIGroupNodeD2Ev=0x08214bd0 _ZTV15CHRINodeSpecial=0x0941f5bc _ZN16CHRIBlockedRouteC1Ev=0x08218f78 _ZN13CHRIMarkedWayC1Ev=0x08219e78 _ZN18CHRIAlternativeWayC1Ev=0x0822bd7c _ZN16CHRIChangeStatusC1Ev=0x08218f4c _ZdlPv=0x0807e414 _ZN15CHRINodeSpecialC1Ev=0x08216af0 _ZN15CHRINodeSpecialD0Ev=0x08217a40 */
#include "CHRINode.h"
#include "CGrmWayNumberPool.h"
#include "navTrace.h"

extern const char s_file[] __asm__("s_0941f5f8");
extern const char s_unhandledSelection[] __asm__("s_0941f654");
extern const char s_noFreeBlocking[] __asm__("s_0941f68c");
extern const char s_adoptFailed[] __asm__("s_0941f6b8");
extern const char s_noFreeWay[] __asm__("s_0941f6fc");
extern const char s_special[] __asm__("s_0941f748");
extern const char s_preferredAdded[] __asm__("s_0941f754");
extern const char s_noPreferred[] __asm__("s_0941f7a4");
extern const char s_preferredRemoved[] __asm__("s_0941f7e8");
extern int isAlternativeChecked __asm__("d_09a32a08");

void navAssert(int condition, const char *file, int line) __asm__("FUN_08e8ba78");
CGrmWayNumberPool *wayNumberPool() __asm__("FUN_082015b8");
int routeWayNumber(const CGrmRouteInfo *info) __asm__("FUN_0820a238");

class CGrmNotifications {
public:
    int guidedTourBlockingGet(int *isBlocked, int *tour) __asm__("FUN_082040bc");
};

CGrmNotifications *grmNotifications() __asm__("FUN_08203bb8");
int activeTrip() __asm__("FUN_08ed0fb8");
int tripChangeCount(int trip) __asm__("FUN_08ed1120");
void saveTrips() __asm__("FUN_08ed0b0c");
int *routeWay(int number) __asm__("FUN_08ecfe04");
int isJourneyWay(int *way) __asm__("FUN_08ecc760");
int journeyOfWay(int *way) __asm__("FUN_08ecc78c");
int nextJourneyId() __asm__("FUN_08ed611c");

static inline int isNegative(int first, int second)
{
    return (first < 0) | (second < 0);
}

CHRINodeSpecial::CHRINodeSpecial()
{
    int count = 0;
    for (int i = 0; i < eBlocked; i++, count++)
        m_nodes[count] = &m_blocked[i];
    for (int i = 0; i < eMarked; i++, count++)
        m_nodes[count] = &m_marked[i];
    m_nodes[count] = &m_alternatives[0];
    if (count != eNodes - 1)
        navAssert(0, s_file, 110);
}

CHRINodeSpecial::~CHRINodeSpecial()
{
}

void CHRINodeSpecial::init(const CHRISegmentId &parent)
{
    setParent(parent);
    m_id.set(0, -1, -1, -1, 0, 2, 0);
    for (int i = 0; i < eBlocked; i++)
        m_blocked[i].setIndex(m_id, i + 4, 0);
    for (int i = 0; i < eMarked; i++)
        m_marked[i].setIndex(m_id, i + 20, 0);
    m_alternatives[0].setIndex(m_id, 4, 0);
    validate();
}

void CHRINodeSpecial::visit(CHRINodeRequest *request)
{
    switch (request->m_selection) {
    case 0:
        request->visitSpecial(this);
        break;
    case 1:
        request->visitSpecial(this);
        visitBlocked(request);
        visitMarked(request);
        visitAlternative(request);
        break;
    case 4:
        request->visitSpecial(this);
        visitMarked(request);
        break;
    case 3:
        request->visitSpecial(this);
        visitBlocked(request);
        break;
    default:
        request->visitSpecial(this);
        break;
    }
}

void CHRINodeSpecial::assign(int type, int option, const CGrmRouteInfo *info)
{
    if (type == 3) {
        for (int i = 0; i < eMarked; i++) {
            CHRIMarkedWay *node = &m_marked[i];
            if (node->wayNumber() == routeWayNumber(info)) {
                CGrmWayNumberPool *pool = wayNumberPool();
                node->setWayId(pool->getId(node->wayNumber()));
                node->validate();
                sendChangedWay();
                break;
            }
        }
    }
}

int CHRINodeSpecial::removeNode(CHRINodeWithWay *node)
{
    int isRemoved = 0;
    if (node->removeWay()) {
        node->invalidate();
        isRemoved = 1;
    }
    return isRemoved;
}

int CHRINodeSpecial::remove(const CHRISegmentId &id)
{
    int isRemoved = 0;
    for (int i = 0; i < eNodes; i++) {
        if (m_nodes[i]->isValid() && m_nodes[i]->id().equals(id)) {
            if (removeNode(m_nodes[i]))
                isRemoved = 1;
            break;
        }
    }
    return isRemoved;
}

int CHRINodeSpecial::clearMarked()
{
    int isRemoved = 0;
    for (int i = 0; i < eMarked; i++) {
        if (m_marked[i].isValid()) {
            removeNode(&m_marked[i]);
            isRemoved = 1;
        }
    }
    return isRemoved;
}

int CHRINodeSpecial::clearBlocked()
{
    int isRemoved = 0;
    for (int i = eFirstFree; i < eBlocked; i++) {
        if (m_blocked[i].isValid() && m_blocked[i].isVisible()) {
            removeNode(&m_blocked[i]);
            isRemoved = 1;
        }
    }
    return isRemoved;
}

int CHRINodeSpecial::clearFirst()
{
    int isRemoved = 0;
    if (m_blocked[0].isValid()) {
        removeNode(&m_blocked[0]);
        isRemoved = 1;
    }
    return isRemoved;
}

int CHRINodeSpecial::clearNodes(int selection)
{
    int isRemoved = 0;
    switch (selection) {
    case 3:
        isRemoved = clearAlternative();
        break;
    case 5:
        isRemoved = clearPreferred();
        break;
    case 6:
        isRemoved = clearFirst();
        break;
    case 7:
        isRemoved = clearBlocked();
        break;
    case 8:
        isRemoved = clearMarked();
        break;
    default:
        navTrace(hriWarning, s_unhandledSelection);
        break;
    }
    return isRemoved;
}

CHRIBlockedRoute *CHRINodeSpecial::freeBlocking()
{
    CHRIBlockedRoute *found = 0;
    for (int i = eFirstFree; i < eBlocked; i++) {
        if (!m_blocked[i].isValid()) {
            found = &m_blocked[i];
            break;
        }
    }
    if (!found)
        navTrace(hriWarning, s_noFreeBlocking);
    return found;
}

CHRIBlockedRoute *CHRINodeSpecial::blockByIndex(int flags, CHRINodeWithWay *node, int start, int end)
{
    CHRIBlockedRoute *blocked = freeBlocking();
    if (blocked && blocked->blockByIndex(flags, node, start, end))
        return blocked;
    return 0;
}

CHRIBlockedRoute *CHRINodeSpecial::blockByDistance(int flags, CHRINodeWithWay *node, int start, int end)
{
    CHRIBlockedRoute *blocked = freeBlocking();
    if (blocked && blocked->blockByDistance(flags, node, start, end))
        return blocked;
    return 0;
}

CHRIBlockedRoute *CHRINodeSpecial::findBlocked(int flags, const CHRISegmentId &id)
{
    CHRIBlockedRoute *found = 0;
    for (int i = 0; i < eBlocked; i++) {
        if (m_blocked[i].id().equals(id)) {
            if (m_blocked[i].isBlocked())
                found = &m_blocked[i];
            break;
        }
    }
    return found;
}

CHRIBlockedRoute *CHRINodeSpecial::adoptAsMarkedWay(int number, int usage, int option, int trip, int segment,
                                                    int changeCount)
{
    CHRIBlockedRoute *node;
    if (usage == 3)
        node = preferredWay();
    else
        node = freeBlocking();
    if (node) {
        if (node->adopt(number, usage, option, trip, segment, changeCount)) {
            node->validate();
        } else {
            navTrace(hriWarning, s_adoptFailed, number, usage, option);
            node = 0;
        }
    } else {
        navTrace(hriWarning, s_noFreeWay, number, usage, option);
    }
    return node;
}

int CHRINodeSpecial::removeForTrip(int trip, int segment, int usage)
{
    int isRemoved = 0;
    for (int i = 0; i < eBlocked; i++) {
        if (m_blocked[i].isValid() && m_blocked[i].usage() == usage && m_blocked[i].isForTrip(trip, segment, -1)) {
            ((CHRINodeWithWay *)&m_blocked[i])->clearWay();
            m_blocked[i].invalidate();
            isRemoved = 1;
        }
    }
    return isRemoved;
}

int CHRINodeSpecial::hasForTrip(int trip, int segment, int changeCount, int usage)
{
    for (int i = 0; i < eBlocked; i++) {
        if (m_blocked[i].isValid() && m_blocked[i].usage() == usage
            && m_blocked[i].isForTrip(trip, segment, changeCount))
            return 1;
    }
    return 0;
}

void CHRINodeSpecial::update()
{
    ((CHRINode *)this)->changeStatus();
}

void CHRINodeSpecial::checkNode(CHRINodeWithWay *node, CHRIChangeStatus &status)
{
    if (!node->isValid() && node->hasWay() && node->isFree()) {
        node->validate();
        if (node->isVisible())
            status.set(eChangedWay);
    }
}

void CHRINodeSpecial::checkAlternative(CHRIChangeStatus &status)
{
    for (int i = 0; i < eAlternatives; i++) {
        if (isAlternativeChecked > 0)
            checkNode(&m_alternatives[i], status);
        else if (m_alternatives[i].isValid())
            m_alternatives[i].checkState();
    }
}

void CHRINodeSpecial::checkBlocked(CHRIChangeStatus &status)
{
    for (int i = 0; i < eBlocked; i++)
        checkNode(&m_blocked[i], status);
}

CHRINodeWithWay *CHRINodeSpecial::findVisible(const CHRISegmentId &id)
{
    CHRINodeWithWay *found = 0;
    for (int i = 0; i < eNodes; i++) {
        if (m_nodes[i]->isValid() && m_nodes[i]->isVisible() && m_nodes[i]->id().equals(id)) {
            found = m_nodes[i];
            break;
        }
    }
    return found;
}

int CHRINodeSpecial::hasVisible()
{
    int isFound = 0;
    for (int i = 0; i < eNodes; i++) {
        if (m_nodes[i]->isValid() && m_nodes[i]->isVisible()) {
            isFound = 1;
            break;
        }
    }
    return isFound;
}

void CHRINodeSpecial::dump()
{
    if (isValid()) {
        print(s_special);
        for (int i = 0; i < eNodes; i++)
            ((CHRINode *)m_nodes[i])->dump();
    }
}

void CHRINodeSpecial::updateGuidedTourBlocking()
{
    STripInfo info;
    int isBlocked;
    int tour;
    if (!grmNotifications()->guidedTourBlockingGet(&isBlocked, &tour))
        return;
    int trip = activeTrip();
    if (isBlocked) {
        if (trip >= 0 && readTrip(trip, &info) == 0 && info.m_segment != info.m_lastSegment && info.m_segment >= 0
            && info.m_segment < 60 && info.m_segments[info.m_segment].m_type == 4) {
            int *way = routeWay(3);
            if (way && isJourneyWay(way) == 1 && journeyOfWay(way) == nextJourneyId()) {
                int changeCount = tripChangeCount(trip);
                if (!hasForTrip(trip, info.m_segment, changeCount, 3)) {
                    adoptAsMarkedWay(3, 3, 0, trip, info.m_segment, changeCount);
                    saveTrips();
                    navTrace(hriInfo, s_preferredAdded, trip, info.m_segment);
                }
            } else {
                navTrace(hriInfo, s_noPreferred);
            }
        }
    } else {
        int changeCount = 0;
        if (trip < 0 || readTrip(trip, &info) < 0)
            info.m_segment = -1;
        else
            changeCount = tripChangeCount(trip);
        CHRIBlockedRoute *route = preferredWay();
        if (route && route->isValid() && route->usage() == 3) {
            if (isNegative(info.m_segment, trip) || !route->isForTrip(trip, info.m_segment, changeCount)) {
                ((CHRINodeWithWay *)route)->clearWay();
                route->invalidate();
                navTrace(hriInfo, s_preferredRemoved);
                isTreeChanged = 1;
            }
        }
    }
}

CHRIChangeStatus CHRINodeSpecial::changeStatus()
{
    CHRIChangeStatus status;
    checkBlocked(status);
    checkAlternative(status);
    updateGuidedTourBlocking();
    return status;
}
