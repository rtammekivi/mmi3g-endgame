/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: _ZN16CHRIChangeStatusC1Ev=0x08218f4c _ZN13CHRINodeTrailC1ERK9CNTMTrail=0x0821688c _ZN13CHRINodeTrailD1Ev=0x08216904 _ZN13CHRIGroupNodeC2Ev=0x08214ba4 _ZTV13CHRINodeTrail=0x0941f554 _ZTV10CHRITrails=0x0941f3b0 _ZN10CHRITrailsD0Ev=0x08216568 _ZdlPv=0x0807e414 */
#include "CHRINode.h"
#include "navTrace.h"

extern const char s_storeDone[] __asm__("s_0941f3c0");
extern const char s_storeFailed[] __asm__("s_0941f400");
extern const char s_storeNotFound[] __asm__("s_0941f43c");
extern const char s_segmentPrefix[] __asm__("s_0941f48c");
extern const char s_segmentSuffix[] __asm__("s_0941f4b8");
extern const char s_visibilityNotFound[] __asm__("s_0941f4bc");
extern const char s_trailSet[] __asm__("s_0941f548");

class CNTMTrail {
public:
    int id() const __asm__("FUN_0820cb2c");
};

class CTrailIterator {
public:
    int operator!=(const CTrailIterator &other) const __asm__("FUN_08215dc0");
    int next() __asm__("FUN_08215da0");
    const CNTMTrail &trail() const __asm__("FUN_0820cbac");

    short m_position;
};

class CNTMTrailManager {
public:
    int removeTrail(int id) __asm__("FUN_0820ca1c");
    CTrailIterator begin() const __asm__("FUN_08215dd8");
    CTrailIterator end() const __asm__("FUN_08215dec");
};

CNTMTrailManager *trailManager() __asm__("FUN_0820c9d8");

class CNavChanges {
public:
    int areTrailsChanged() __asm__("FUN_08203ecc");
};

CNavChanges *navChanges() __asm__("FUN_08203bb8");

int addNode(CNodeListMsg *message, const CHRINode *node, int selection) __asm__("FUN_082058e4");

int CTrailIterator::operator!=(const CTrailIterator &other) const
{
    int own = m_position;
    return other.m_position != own;
}

void CHRITrailSet::init(const CHRISegmentId &parent)
{
    setParent(parent);
    m_id.set(0, -1, -1, -1, 0, 3, 0);
    validate();
}

void CHRITrailSet::visitTrails(CHRINodeRequest *request)
{
    for (unsigned i = 0; i < m_trails.size(); i++) {
        if (m_trails.at(i)->isValid())
            ((CHRINode *)m_trails.at(i))->visit(request);
    }
}

void CHRITrailSet::visit(CHRINodeRequest *request)
{
    switch (request->m_selection) {
    case 0:
        request->visitTrailSet(this);
        break;
    case 1:
    case 5:
        request->visitTrailSet(this);
        visitTrails(request);
        break;
    }
}

void CHRITrailSet::collect(int selection, CNodeListMsg *message)
{
    for (unsigned i = 0; i < m_trails.size(); i++) {
        if (m_trails.at(i)->isValid())
            addNode(message, m_trails.at(i), selection);
    }
}

CHRINodeTrail *CHRITrailSet::findTrail(const CHRISegmentId &id, unsigned *index)
{
    CHRINodeTrail *found = 0;
    for (*index = 0; *index < m_trails.size(); (*index)++) {
        if (m_trails.at(*index)->isValid() && m_trails.at(*index)->id().equals(id)) {
            found = m_trails.at(*index);
            break;
        }
    }
    return found;
}

void CHRITrailSet::storeMetaInfo(const CHRISegmentId &id, const CTrailInfo &info)
{
    CHRINodeTrail *node = trail(id);
    if (node) {
        if (node->storeMetaInfo(info))
            navTrace(hriError, s_storeDone);
        else
            navTrace(hriError, s_storeFailed);
    } else {
        navTrace(hriError, s_storeNotFound);
        id.trace(hriError, s_segmentPrefix, s_segmentSuffix);
    }
}

void CHRITrailSet::setVisibility(const CHRISegmentId &id, int visibility)
{
    CHRINodeTrail *node = trail(id);
    if (node) {
        node->setVisibility(visibility);
    } else {
        navTrace(hriError, s_visibilityNotFound);
        id.trace(hriError, s_segmentPrefix, s_segmentSuffix);
    }
}

int CHRITrailSet::findChild(const CHRISegmentId &id)
{
    const CHRINodeTrail *found = 0;
    for (unsigned i = 0; i < m_trails.size(); i++) {
        const CHRITrails &trails = m_trails;
        if (trails.at(i)->isValid() && trails.at(i)->id().equals(id)) {
            found = trails.at(i);
            break;
        }
    }
    return (int)found;
}

int CHRITrailSet::removeAll()
{
    int isRemoved = 0;
    for (unsigned i = 0; i < m_trails.size(); i++) {
        if (m_trails.at(i)->isValid()) {
            int id = m_trails.at(i)->id().trailId();
            if (trailManager()->removeTrail(id))
                isRemoved = 1;
        }
    }
    m_trails.clear();
    return isRemoved;
}

void CHRITrailSet::dump()
{
    if (isValid()) {
        print(s_trailSet);
        for (unsigned i = 0; i < m_trails.size(); i++) {
            const CHRITrails &trails = m_trails;
            ((CHRINode *)trails.at(i))->dump();
        }
    }
}

CHRIChangeStatus CHRITrailSet::changeStatus()
{
    CHRIChangeStatus status;
    if (navChanges()->areTrailsChanged()) {
        ((CHRINode *)this)->update();
        status.set(eChangedWay);
    }
    return status;
}

void CHRITrailSet::update()
{
    m_trails.clear();
    for (CTrailIterator position = trailManager()->begin(); position != trailManager()->end(); position.next())
        m_trails.append(CHRINodeTrail(position.trail()));
}

CHRITrails::~CHRITrails()
{
}

void CHRITrails::remove(unsigned index)
{
    if (index < m_count) {
        for (unsigned i = index; i + 1 < eMaximum; i++)
            m_trails[i] = m_trails[i + 1];
        m_count--;
    }
}

CHRINodeTrail::CHRINodeTrail(const CNTMTrail &trail)
    : m_trailId(trail.id()), m_visibility(2)
{
    m_id.set(0, m_trailId, -1, -1, 1, 3, 0);
    validate();
}

CHRINodeTrail &CHRINodeTrail::operator=(const CHRINodeTrail &other)
{
    CHRIGroupNode::operator=(other);
    m_trailId = other.m_trailId;
    m_visibility = other.m_visibility;
    return *this;
}

int CHRINodeTrail::removeTrail()
{
    int isRemoved = 0;
    if (trailManager()->removeTrail((unsigned short)m_trailId)) {
        sendRemoved();
        isRemoved = 1;
    }
    return isRemoved;
}
