/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN16CHRIChangeStatusC1Ev=0x08218f4c _ZN14CNavCoordinateC1Ev=0x0820827c _ZN17CHRITemporaryNodeC1Ev=0x08214594 _ZN17CHRITemporaryNodeD1Ev=0x082145b8 _ZN13CHRISegmentIdC1Ev=0x08213d3c _ZN10CStartInfoC1Eii=0x08ed65d0 */
#include "CHRINode.h"
#include "CGrmNotifications.h"
#include "navTrace.h"

extern const char s_wrongType[] __asm__("s_0941e7e8");
extern const char s_invalidWay[] __asm__("s_0941e834");

extern const char s_noTravelled[] __asm__("s_0941e870");
extern const char s_guidanceDetected[] __asm__("s_0941e89c");
extern const char s_guidanceLeft[] __asm__("s_0941e8c8");
extern const char s_planned[] __asm__("s_0941e8f8");
extern const char s_travelled[] __asm__("s_0941e90c");
extern const char s_tripGuidanceLeft[] __asm__("s_0941e924");
extern const char s_alternative[] __asm__("s_0941e950");
extern const char s_correction[] __asm__("s_0941e968");

class CGrmRouteInfo {
public:
    int state() const __asm__("FUN_08212c58");
    int number() const __asm__("FUN_0820a238");
    int start() const __asm__("FUN_0820a222");
    int startOffset() const __asm__("FUN_0820ab0a");
    int end() const __asm__("FUN_0820ab1e");
    int endOffset() const __asm__("FUN_08212c44");
};

class CStartInfo {
public:
    CStartInfo(int number, int type);
    int id() const __asm__("FUN_08ed6644");

private:
    int m_data[6];
};

struct STripSegmentInfo {
    int m_0[3];
    int m_state;
};

class CNavClientMsg {
public:
    int isConnected() const __asm__("FUN_082086f4");
};

CNavClientMsg *navClientMsg() __asm__("FUN_08208448");
CGrmNotifications *grmNotifications() __asm__("FUN_08203bb8");
int nextJourneyId() __asm__("FUN_08ed611c");
int readTripPosition(int trip, int *segment) __asm__("FUN_08ed0df8");
int readSegmentInfo(int trip, int segment, STripSegmentInfo *info) __asm__("FUN_08ed152c");
int startWay(int *way, int option, int id) __asm__("FUN_08ecbf70");

int CHRITripSegment::readInfo(STripSegmentInfo *info)
{
    int isRead = 0;
    if (readSegmentInfo(m_id.trip(), m_id.segment(), info) == 0)
        isRead = 1;
    return isRead;
}

CHRIChangeStatus CHRITripSegment::changeStatus()
{
    CHRIChangeStatus status;
    int position = -1;
    int isGuided = 0;
    bool isLeft = false;
    if (readTripPosition(m_way.tripNumber(), &position)) {
        navTrace(hriError, s_noTravelled, m_way.tripNumber());
        position = -1;
    }
    if (m_way.isActive()) {
        if (m_way.isAlternative()) {
            if (!m_way.isCurrent() && navClientMsg()->isConnected()) {
                m_journeyId = nextJourneyId();
                m_way.setState(1);
                status.set(eChangedState);
                navTrace(hriInfo, s_guidanceDetected, m_journeyId);
                if (m_way.level())
                    isGuided = 1;
            }
        } else {
            if (m_way.isCurrent()) {
                navTrace(hriInfo, s_guidanceLeft, m_journeyId);
                m_journeyId = -1;
                m_way.clear();
                m_way.setNumber(-1);
                status.set(eChangedState);
                isLeft = true;
            }
            if (m_way.segmentNumber() > position && m_way.state() != 3) {
                navTrace(hriInfo, s_planned);
                m_way.setState(3);
                status.set(eChangedState);
            }
            if (m_way.segmentNumber() <= position && m_way.state() != 5) {
                navTrace(hriInfo, s_travelled);
                m_way.setState(5);
                status.set(eChangedState);
                isLeft = true;
            }
        }
    } else if (m_way.state() != 4) {
        if (m_way.isCurrent()) {
            navTrace(hriInfo, s_tripGuidanceLeft, m_journeyId);
            m_journeyId = -1;
            m_way.clear();
            m_way.setNumber(-1);
            isLeft = true;
        }
        navTrace(hriInfo, s_alternative);
        m_way.setState(4);
        status.set(eChangedState);
    }
    int isNew = 0;
    if (m_way.isChanged(&isNew)) {
        int wayId = m_way.wayId();
        if (m_way.isCurrent()) {
            if (m_way.isAvailable()) {
                int level = m_way.level();
                collectChanges(status, wayId);
                SGrmDestinationInfo info;
                if (grmNotifications()->routeGuidanceDestinationInfoGet(&info))
                    m_way.setDestinationInfo(info);
                SGrmNewWay newWay;
                int hasNewWay = grmNotifications()->routeGuidanceNewWayGet(&newWay);
                if (level == m_way.level() && !isNew) {
                    if (hasNewWay) {
                        unsigned used = m_way.usedVectors();
                        unsigned all = m_way.allVectors();
                        int correction = 0;
                        if (used < all)
                            correction = all - used;
                        if (newWay.m_priority > correction)
                            status.m_distance = newWay.m_priority - correction;
                        navTrace(hriInfo, s_correction, used, all, correction);
                    }
                }
                if (hasNewWay && newWay.m_4 != -1) {
                    CHRITemporaryNode node;
                    node.assign(CHRISegmentId(), newWay.m_4);
                    node.setSegment(m_id);
                    node.validate();
                    m_way.setNodeId(node.id());
                    grmNotifications()->setNewNode(&newWay, node);
                }
                if (m_way.level())
                    isGuided = 1;
            }
        } else {
            collectChanges(status, wayId);
        }
    } else if (m_way.isStateChanged()) {
        status.set(eChangedState);
    }
    if (isLeft || isGuided) {
        STripSegmentInfo info;
        if (readInfo(&info) && info.m_state == 4)
            grmNotifications()->setLeftSegment(isGuided, isLeft);
    }
    return status;
}

void CHRITripSegment::update()
{
    m_way.clear();
    m_way.setNumber(-1);
    m_way.clearDistances();
    if (m_way.isActive())
        m_way.setState(3);
    else
        m_way.setState(4);
    m_way.setExpansion(0);
    ((CHRINode *)this)->changeStatus();
    m_id.assign(&m_way);
}

void CHRITripSegment::assign(int type, const CGrmRouteInfo *info)
{
    CHRIChangeStatus status;
    if (info->state() == 1) {
        m_way.setRange(-1, info->start(), info->startOffset(), info->end(), info->endOffset());
        m_way.release();
        status.set(eChangedState);
        sendChangeStatus(status);
    } else {
        switch (type) {
        case 2:
            m_way.setWay(info->number(), info->start(), info->startOffset(), info->end(), info->endOffset());
            if (info->number() == -1) {
                status.set(eChangedState);
                sendChangeStatus(status);
            } else {
                collectChanges(status, m_way.wayId());
                sendChangeStatus(status);
            }
            break;
        case 1:
            m_way.setRange(info->number(), info->start(), info->startOffset(), info->end(), info->endOffset());
            status.set(eChangedState);
            sendChangeStatus(status);
            break;
        default:
            navTrace(hriWarning, s_wrongType, m_way.tripNumber(), m_way.segmentNumber(), type);
            break;
        }
    }
}

void CHRITripSegment::assignWay(int number)
{
    if (number != -1) {
        m_way.setWay(number, 4, CNavCoordinate(), CNavCoordinate(), 0);
        CStartInfo info(number, 4);
        startWay(m_way.data(), 0, info.id());
        CHRIChangeStatus status;
        collectChanges(status, m_way.wayId());
        sendChangeStatus(status);
    } else {
        navTrace(hriWarning, s_invalidWay);
    }
}
