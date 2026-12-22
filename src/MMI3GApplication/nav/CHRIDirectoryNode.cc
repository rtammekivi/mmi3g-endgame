/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: _ZN13CHRIGroupNodeC2Ev=0x08214ba4 _ZN13CHRIGroupNodeD2Ev=0x08214bd0 _ZTV17CHRIDirectoryNode=0x0941f8d0 _ZN8CHRITripC1Ev=0x0821356c _ZN15CHRINodeSpecialC1Ev=0x08216af0 _ZN15CHRINodeSpecialD1Ev=0x081fd36c _ZN12CHRITrailSetC1Ev=0x08216828 _ZN12CHRITrailSetD1Ev=0x08215e90 _ZN15CHRIPendingNodeC1Ev=0x082143e0 _ZN15CHRIPendingNodeD1Ev=0x08214404 _ZN17CHRIGuidedTourSetC1Ev=0x08214d80 _ZN17CHRIGuidedTourSetD1Ev=0x08214e44 _ZN16CHRIChangeStatusC1Ev=0x08218f4c _ZdlPv=0x0807e414 _ZN17CHRIDirectoryNodeC1Ev=0x08217e80 _ZN17CHRIDirectoryNodeD0Ev=0x08218eb0 */
#include "CHRINode.h"
#include "navTrace.h"

extern const char s_unhandledSelection[] __asm__("s_0941f90c");
extern const char s_criterion[] __asm__("s_0941f944");
extern const char s_invalidId[] __asm__("s_0941f988");
extern const char s_invalidChildId[] __asm__("s_0941f9c0");
extern const char s_unhandledVisibility[] __asm__("s_0941f9f8");
extern const char s_unhandledMetaInfo[] __asm__("s_0941fa40");
extern const char s_unhandledRoute[] __asm__("s_0941fa80");
extern const char s_noNode[] __asm__("s_0941fac8");
extern const char s_blockPrefix[] __asm__("s_0941fafc");
extern const char s_blockSuffix[] __asm__("s_0941fb18");
extern const char s_unknownType[] __asm__("s_0941fb1c");
extern const char s_mismatch[] __asm__("s_0941fb50");
extern const char s_emptyRange[] __asm__("s_0941fb80");
extern const char s_openRange[] __asm__("s_0941fbac");
extern const char s_noFromNode[] __asm__("s_0941fbec");
extern const char s_clearFailed[] __asm__("s_0941fc24");
extern const char s_directory[] __asm__("s_0941fc70");

int addNode(CNodeListMsg *message, const CHRISegmentId &id, int selection, int size, int expansion)
    __asm__("FUN_08205aa8");
int currentTrip() __asm__("FUN_08ed0fb8");
int isTripIndex(int index, int size) __asm__("FUN_0820ba72");
int isInTrips(int index, int size) __asm__("FUN_0821820c");
int tripIndex(const CGrmRouteInfo *info) __asm__("FUN_0820aac4");
int isTripAvailable(int trip) __asm__("FUN_08ed12e8");
int isFlagSet(int flags, int flag) __asm__("FUN_081fdbc4");

CHRIDirectoryNode::CHRIDirectoryNode()
{
    setParent(m_id);
    for (int i = 0; i < eTrips; i++)
        m_trips[i].init(m_id, i);
    m_special.init(m_id);
    m_trails.init(m_id);
    m_pending.init(m_id);
    m_guidedTours.init(m_id);
}

CHRIDirectoryNode::~CHRIDirectoryNode()
{
}

void CHRIDirectoryNode::visitTrips(CHRINodeRequest *request)
{
    for (int i = 0; i < eTrips; i++) {
        if (m_trips[i].isValid())
            ((CHRINode *)&m_trips[i])->visit(request);
    }
}

void CHRIDirectoryNode::visit(CHRINodeRequest *request)
{
    switch (request->m_selection) {
    case 0:
        request->visitDirectory(this);
        break;
    case 1:
        request->visitDirectory(this);
        visitTrips(request);
        m_special.CHRINodeSpecial::visit(request);
        m_trails.CHRITrailSet::visit(request);
        m_pending.CHRIPendingNode::visit(request);
        m_guidedTours.CHRIGuidedTourSet::visit(request);
        break;
    case 3:
    case 4:
        request->visitDirectory(this);
        m_special.CHRINodeSpecial::visit(request);
        break;
    case 2:
        request->visitDirectory(this);
        visitTrips(request);
        break;
    case 5:
        request->visitDirectory(this);
        m_trails.CHRITrailSet::visit(request);
        break;
    case 6:
        request->visitDirectory(this);
        m_pending.CHRIPendingNode::visit(request);
        break;
    default:
        request->visitDirectory(this);
        break;
    }
}

CHRITripSegment *CHRIDirectoryNode::findTripSegment(int selection)
{
    CHRITripSegment *found = 0;
    switch (selection) {
    case 1:
    case 2: {
        int trip = currentTrip();
        if (isTripIndex(trip, eTrips) && m_trips[trip].isValid())
            found = m_trips[trip].findSegment(selection);
        break;
    }
    default:
        navTrace(hriError, s_unhandledSelection, selection);
        break;
    }
    return found;
}

CHRITripSegment *CHRIDirectoryNode::tripSegment(int trip, int segment)
{
    CHRITripSegment *found = 0;
    if (isInTrips(trip, eTrips)) {
        if (m_trips[trip].isValid())
            found = m_trips[trip].segment(segment);
    }
    return found;
}

void CHRIDirectoryNode::getNodes(int criterion, int selection, CNodeListMsg *message, int option)
{
    switch (criterion) {
    case 10:
        if (m_pending.isValid())
            addNode(message, m_pending.id(), selection, m_pending.size(), m_pending.expansion());
        break;
    case 9:
        if (m_trails.isValid())
            addNode(message, m_trails.id(), selection, m_trails.size(), m_trails.expansion());
        break;
    case 3:
        if (m_special.isValid())
            addNode(message, m_special.id(), selection, m_special.hasVisible(), m_special.expansion());
        break;
    case 4:
        for (int i = 0; i < eTrips; i++) {
            CHRINode *trip = &m_trips[i];
            if (trip->isValid())
                addNode(message, trip->id(), selection, trip->childCount(), trip->expansion());
        }
        break;
    case 11:
        if (m_guidedTours.isValid())
            addNode(message, m_guidedTours.id(), selection, m_guidedTours.isExpandable(option),
                    m_guidedTours.expansion());
        break;
    default:
        navTrace(hriWarning, s_criterion, criterion);
        break;
    }
}

int CHRIDirectoryNode::findChild(const CHRISegmentId &id)
{
    int found = 0;
    switch (id.level()) {
    case 2:
        found = m_special.find(id);
        break;
    case 1:
    case 5:
    case 6:
        for (int i = 0; i < eTrips; i++) {
            found = m_trips[i].find(id);
            if (found)
                break;
        }
        break;
    case 3:
        found = m_trails.find(id);
        break;
    case 7:
        found = (int)&m_guidedTours;
        break;
    case 8:
        found = m_guidedTours.find(id);
        break;
    default:
        navTrace(hriWarning, s_invalidChildId);
        break;
    }
    return found;
}

CHRINodeWithWay *CHRIDirectoryNode::findNodeWithWay(const CHRISegmentId &id)
{
    CHRINodeWithWay *found = 0;
    if (id.isTrip())
        found = tripSegment(id.trip(), id.segment());
    else if (id.level() == 4)
        found = (CHRINodeWithWay *)m_pending.findWay(id);
    else if (id.isSpecial())
        found = m_special.findVisible(id);
    else
        navTrace(hriError, s_invalidId);
    return found;
}

void CHRIDirectoryNode::setVisibility(const CHRISegmentId &id, int visibility)
{
    if (id.level() == 3)
        m_trails.setVisibility(id, visibility);
    else
        navTrace(hriError, s_unhandledVisibility, id.level());
}

void CHRIDirectoryNode::storeMetaInfo(const CHRISegmentId &id, const CTrailInfo &info)
{
    if (id.level() == 3)
        m_trails.storeMetaInfo(id, info);
    else
        navTrace(hriError, s_unhandledMetaInfo, id.level());
}

void CHRIDirectoryNode::assignTrip(int type, const CGrmRouteInfo *info)
{
    int trip = tripIndex(info);
    if (isInTrips(trip, eTrips)) {
        if (m_trips[trip].isValid())
            m_trips[trip].assign(type, info);
    }
}

void CHRIDirectoryNode::assign(int type, int option, const CGrmRouteInfo *info)
{
    switch (type) {
    case 3:
        m_special.assign(type, option, info);
        break;
    case 4:
        assignTrip(option, info);
        break;
    default:
        navTrace(hriError, s_unhandledRoute, type);
        break;
    }
}

CHRIBlockedRoute *CHRIDirectoryNode::blockCurrent(int flags, int selection, int length)
{
    CHRIBlockedRoute *blocked = 0;
    CHRITripSegment *segment = findTripSegment(selection);
    if (segment)
        blocked = m_special.blockByLength(flags, segment, length);
    return blocked;
}

CHRIBlockedRoute *CHRIDirectoryNode::block(int flags, const CHRISegmentId &id)
{
    CHRIBlockedRoute *blocked = 0;
    if (id.isTrip()) {
        CHRINodeWithWay *node = findNodeWithWay(id);
        if (node) {
            blocked = m_special.blockByIndex(flags, node, id.entry(), id.exit());
        } else {
            navTrace(hriWarning, s_noNode);
            id.trace(hriWarning, s_blockPrefix, s_blockSuffix);
        }
    } else if (id.isSpecial()) {
        blocked = m_special.findBlocked(flags, id);
    } else {
        navTrace(hriWarning, s_unknownType);
        id.trace(hriWarning, s_blockPrefix, s_blockSuffix);
    }
    return blocked;
}

CHRIBlockedRoute *CHRIDirectoryNode::blockByDistance(int flags, const CHRISegmentId &id, int start, int end)
{
    CHRIBlockedRoute *blocked = 0;
    CHRITripSegment *segment = tripSegment(id.trip(), id.segment());
    if (segment) {
        blocked = m_special.blockByDistance(flags, segment, start, end);
    } else {
        navTrace(hriWarning, s_noNode);
        id.trace(hriWarning, s_blockPrefix, s_blockSuffix);
    }
    return blocked;
}

CHRIBlockedRoute *CHRIDirectoryNode::block(int flags, const CHRISegmentId &from, const CHRISegmentId &to)
{
    CHRIBlockedRoute *blocked = 0;
    if (from.level() != to.level() || from.trip() != to.trip() || from.segment() != to.segment()) {
        navTrace(hriWarning, s_mismatch);
        from.trace(hriWarning, s_blockPrefix, s_blockSuffix);
        to.trace(hriWarning, s_blockPrefix, s_blockSuffix);
    } else {
        CHRITripSegment *segment = tripSegment(from.trip(), from.segment());
        if (segment) {
            if (isFlagSet(flags, 0x800)) {
                if (from.equals(to)) {
                    navTrace(hriWarning, s_emptyRange);
                } else {
                    blocked = m_special.blockByIndex(flags, segment, from.exit(), to.entry());
                    navTrace(hriInfo, s_openRange);
                }
            } else {
                blocked = m_special.blockByIndex(flags, segment, from.entry(), to.exit());
            }
        } else {
            navTrace(hriWarning, s_noFromNode);
            from.trace(hriWarning, s_blockPrefix, s_blockSuffix);
        }
    }
    return blocked;
}

int CHRIDirectoryNode::remove(const CHRISegmentId &id)
{
    if (id.isSpecial())
        return m_special.removeId(id);
    if (id.level() == 3)
        return m_trails.removeTrail(id);
    return 0;
}

int CHRIDirectoryNode::clearNodes(unsigned selection)
{
    int isRemoved = 0;
    switch (selection) {
    case 3:
    case 5:
    case 6:
    case 7:
    case 8:
        isRemoved = m_special.clearNodes(selection);
        break;
    case 0:
    case 1:
    case 2:
    case 4:
    case 10:
    case 11:
        navTrace(hriWarning, s_clearFailed, selection);
        break;
    case 9:
        isRemoved = m_trails.removeTrails();
        break;
    }
    return isRemoved;
}

CHRIChangeStatus CHRIDirectoryNode::changeStatus()
{
    CHRIChangeStatus status;
    for (int i = 0; i < eTrips; i++) {
        if (!m_trips[i].isValid() && isTripAvailable(i)) {
            m_trips[i].validate();
            status.set(eChangedWay);
        }
    }
    return status;
}

void CHRIDirectoryNode::dump()
{
    isTreeChanged = 0;
    print(s_directory);
    for (int i = 0; i < eTrips; i++)
        ((CHRINode *)&m_trips[i])->dump();
    m_special.CHRINodeSpecial::dump();
    m_trails.CHRITrailSet::dump();
    m_pending.CHRIPendingNode::dump();
    m_guidedTours.CHRIGuidedTourSet::dump();
}
