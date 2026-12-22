/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: _ZN16CHRIChangeStatusC1Ev=0x08218f4c _ZN14CNavCoordinateC1Ev=0x0820827c _ZN10CStartInfoC1Eii=0x08ed65d0 */
#include "CHRINode.h"
#include "navTrace.h"

extern const char s_wrongType[] __asm__("s_0941e7e8");
extern const char s_invalidWay[] __asm__("s_0941e834");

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

int isBeforeSegment(int trip, int segment, int position) __asm__("FUN_08ed152c");
int startWay(int *way, int option, int id) __asm__("FUN_08ecbf70");

int CHRITripSegment::isBefore(int position)
{
    int isBefore = 0;
    if (isBeforeSegment(m_id.trip(), m_id.segment(), position) == 0)
        isBefore = 1;
    return isBefore;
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
