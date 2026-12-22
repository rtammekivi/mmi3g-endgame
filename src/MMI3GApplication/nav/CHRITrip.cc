/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: _ZN8CHRINodeC2Ev=0x08217ae8 _ZN8CHRINodeD2Ev=0x08217b1c _ZTV8CHRITrip=0x0941e9ac _ZN15CHRITripSegmentC1Ev=0x08212c8c _ZN16CHRIChangeStatusC1Ev=0x08218f4c _ZdlPv=0x0807e414 _ZN8CHRITripC1Ev=0x0821356c _ZN8CHRITripD1Ev=0x08213c54 _ZN8CHRITripD0Ev=0x08213ca4 */
#include "CHRINode.h"
#include "navTrace.h"

extern const char s_unknownSelection[] __asm__("s_0941e9e8");
extern const char s_trip[] __asm__("s_0941ea24");

int segmentIndex(const CGrmRouteInfo *info) __asm__("FUN_0820aadc");

CHRITrip::CHRITrip()
    : m_segmentCount(0)
{
}

CHRITrip::~CHRITrip()
{
}

void CHRITrip::init(const CHRISegmentId &parent, int trip)
{
    setParent(parent);
    m_id.set(trip, -1, -1, -1, 0, 1, -1);
    for (int i = 0; i < eSegments; i++)
        m_segments[i].init(m_id, trip, i);
}

void CHRITrip::visitSegments(CHRINodeRequest *request)
{
    for (int i = 0; i < eSegments; i++) {
        if (!m_segments[i].isValid())
            break;
        m_segments[i].visit(request);
    }
}

void CHRITrip::visit(CHRINodeRequest *request)
{
    switch (request->m_selection) {
    case 0:
        request->visitTrip(this);
        break;
    case 1:
    case 2:
        request->visitTrip(this);
        visitSegments(request);
        break;
    default:
        request->visitTrip(this);
        break;
    }
}

CHRITripSegment *CHRITrip::findSegment(int selection)
{
    CHRITripSegment *found = 0;
    for (int i = 0; i < m_segmentCount; i++) {
        CHRITripSegment *segment = &m_segments[i];
        if (segment->isValid()) {
            switch (selection) {
            case 1:
                if (segment->way()->isCurrent())
                    found = segment;
                break;
            case 2:
                if (i > 0 && m_segments[i - 1].way()->isCurrent())
                    found = segment;
                break;
            default:
                navTrace(hriWarning, s_unknownSelection, selection);
                break;
            }
        }
    }
    return found;
}

CHRITripSegment *CHRITrip::segment(int index)
{
    CHRITripSegment *found = 0;
    if (isInRange(index, eSegments)) {
        CHRITripSegment *segment = &m_segments[index];
        if (segment->isValid())
            found = segment;
    }
    return found;
}

void CHRITrip::assign(int type, const CGrmRouteInfo *info)
{
    int index = segmentIndex(info);
    if (isInRange(index, eSegments)) {
        CHRITripSegment *segment = &m_segments[index];
        if (segment->isValid())
            segment->assign(type, info);
    }
}

CHRIChangeStatus CHRITrip::changeStatus()
{
    CHRIChangeStatus status;
    STripInfo info;
    if (readTrip(m_id.trip(), &info) == 0) {
        if (m_id.extra() != info.m_changeCount || !info.isActive()) {
            status.set(eRemoved);
            for (int i = 0; i < m_segmentCount; i++)
                m_segments[i].removeTrip();
            invalidate();
        } else if (info.m_segmentCount > 8) {
            if (m_segments[0].way()->isActive() && m_segments[0].way()->state() == 4) {
                status.set(eChangedWay);
                validate();
            }
            if (!m_segments[0].way()->isActive() && m_segments[0].way()->state() != 4) {
                status.set(eChangedWay);
                validate();
            }
        }
    }
    return status;
}

void CHRITrip::setSegmentCount(int count)
{
    int i;
    for (i = 0; i < count; i++) {
        m_segments[i].init(m_id, m_id.trip(), i);
        m_segments[i].validate();
    }
    for (i = count; i < m_segmentCount; i++)
        m_segments[i].invalidate();
    m_segmentCount = count;
}

void CHRITrip::update()
{
    STripInfo info;
    if (readTrip(m_id.trip(), &info) == 0 && (info.m_flags & 1) && info.m_segmentCount > 0) {
        setChangeCount(info.m_changeCount);
        setSegmentCount(info.m_segmentCount);
    }
}

void CHRITrip::dump()
{
    if (isValid()) {
        print(s_trip);
        for (int i = 0; i < eSegments; i++)
            m_segments[i].dump();
    }
}
