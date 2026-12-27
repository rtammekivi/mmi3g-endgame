/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _Znwj=0x0807e738 _ZdlPv=0x0807e414 memcpy=0x08049910 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN15CGTmcNavDevCtrlC2Ei=0x080f90e4 _ZN15CGTmcNavDevCtrlD2Ev=0x080d4320 _ZN8CTmcTaskC2EP16CTmcSharedMemoryiPS_=0x080f92b0 _ZN8CTmcTaskD2Ev=0x080f9368 _ZN8CTmcTask8onUpdateER20CTmcStorageIdUpdates=0x080f9454 _ZN8CTmcTask13createStorageEiP15CTmcStorageBase=0x080f94a4 _ZN8CTmcTask8setStateEi=0x080f9504 _ZN8CTmcTask7refreshEv=0x080f9554 _ZN8CTmcTask9setRegionEiii=0x080f97e0 _ZN20CGTmcCoordSortVectorC1EP16CTmcSharedMemory=0x08d62f84 _ZN9CGTmcRectC1Ev=0x08d61790 _ZN9CGTmcRectC1ERK10CGTmcCoordi=0x08d617d4 _ZN10CGTmcCoordC1Eii=0x08d62482 _ZN10CTmcIdListC1Ev=0x08073e7c _ZN10CTmcIdListD1Ev=0x0804d504 _ZN14CTmcStringListC1Ev=0x080642b0 _ZN14CTmcStringListD1Ev=0x0804d4b0 _ZN20CTmcStorageIdUpdatesC1Ev=0x080f84ec _ZN20CTmcStorageIdUpdatesD1Ev=0x080f84b4 _ZN19CTmcStorageIdUpdateC1Ev=0x080f8458 _ZN19CTmcStorageIdUpdateC1Eiii=0x080f8880 _ZN12CTmcPositionC1Ev=0x080d4288 _ZN7CHBListI9CGTmcRectEC1Ev=0x08d5fe44 _ZN7CHBListI9CGTmcRectED1Ev=0x08d60080 _ZN7CHBListI9CGTmcRectE5clearEv=0x08d60330 _ZN7CHBListI9CGTmcRectEixEi=0x08d600a8 _ZTV26CGTmcVehicleDistanceFilter=0x0983bc88 _ZN26CGTmcVehicleDistanceFilterC1EP16CTmcSharedMemoryiiiP8CTmcTask=0x08d5fcc0 _ZN26CGTmcVehicleDistanceFilterD1Ev=0x08d5fd6c _ZN26CGTmcVehicleDistanceFilterD0Ev=0x08d5fde0 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGTmcVehicleDistanceFilter.h"
#include "CHBTrace.h"
#include "CTmcSharedMemory.h"

enum { TRACE_LINES = 8, TRACE_POSITIONS = 64 };
enum { ATTRIBUTE_POSITION = 0xc000000a };

template <> CHBList<CGTmcRect>::CHBList();
template <> CHBList<CGTmcRect>::~CHBList();
template <> void CHBList<CGTmcRect>::clear();
template <> CGTmcRect &CHBList<CGTmcRect>::operator[](int i);

class CTmcTarget {
public:
    CTmcTarget(int x, int y, unsigned short code)
    {
        m_x = x;
        m_y = y;
        m_code = code;
        m_8 = 0;
        m_9 = 0;
    }

private:
    int m_x;
    int m_y;
    unsigned char m_8;
    unsigned char m_9;
    unsigned short m_code;
};

int absolute(int value) __asm__("FUN_0804cdac");
int distanceX(const CTmcReferencePosition &from, const CTmcTarget &to) __asm__("FUN_08ca8118");
int distanceY(const CTmcReferencePosition &from, const CTmcTarget &to) __asm__("FUN_08ca7eae");
void resizeIds(CTmcIdList &storageIds, int count, const int &value) __asm__("FUN_0814b1e0");

extern const CHBTraceInfo traceInfo __asm__("d_09d0f4a4");
extern const char s_noCoordinates[] __asm__("s_0983c000");
extern const char s_distance[] __asm__("s_0983c014");
extern const char s_notInserted[] __asm__("s_0983c044");
extern const char s_reason[] __asm__("s_0983c078");
extern const char s_inserted[] __asm__("s_0983c080");

CGTmcVehicleDistanceFilter::CGTmcVehicleDistanceFilter(CTmcSharedMemory *memory, int minimumDistance,
                                                       int halfSideLength, int priority, CTmcTask *parent)
    : CGTmcNavDevCtrl(minimumDistance), CTmcTask(memory, priority, parent), m_coords(new CGTmcCoordSortVector(memory)),
      m_halfSideLength(halfSideLength), m_isEnabled(1)
{
}

CGTmcVehicleDistanceFilter::~CGTmcVehicleDistanceFilter()
{
    delete m_coords;
    m_coords = 0;
}

void CGTmcVehicleDistanceFilter::setRegion(int halfSideLength, int interval, int isEnabled)
{
    if (isEnabled != m_isEnabled) {
        if (isEnabled) {
            request(ATTRIBUTE_POSITION, true);
            m_halfSideLength = halfSideLength;
            applyRegion();
        } else {
            request(ATTRIBUTE_POSITION, false);
        }
        m_isEnabled = isEnabled;
    }
    if (m_halfSideLength != halfSideLength) {
        m_halfSideLength = halfSideLength;
        applyRegion();
    }
    if (m_isEnabled)
        setMinimumDistance(interval);
    CTmcTask::setRegion(halfSideLength, interval, isEnabled);
}

void CGTmcVehicleDistanceFilter::addUpdates(int type, const CTmcIdList &storageIds, CTmcStorageIdUpdates &updates) const
{
    int i;
    for (i = 0; i + 1 < storageIds.count(); i += 2)
        updates.append(CTmcStorageIdUpdate(type, storageIds[i], storageIds[i + 1]));
    if (i < storageIds.count())
        updates.append(CTmcStorageIdUpdate(type, storageIds[i], 0));
}

void CGTmcVehicleDistanceFilter::onReferenceChanged(const CTmcReferencePosition &position)
{
    CTmcStorageIdUpdates updates;
    if (!m_isEnabled)
        return;
    if (m_rect.isEmpty()) {
        CTmcIdList storageIds;
        m_coords->getOutsideRectangle(CGTmcRect(CGTmcCoord(position.m_x, position.m_y), m_halfSideLength), storageIds);
        addUpdates(CTmcStorageIdUpdate::REMOVE, storageIds, updates);
        m_coords->getInsideRectangle(CGTmcRect(CGTmcCoord(position.m_x, position.m_y), m_halfSideLength), storageIds,
                                     CGTmcCoordSort::eNone);
        addUpdates(CTmcStorageIdUpdate::INSERT, storageIds, updates);
    } else {
        CTmcIdList storageIds;
        CHBList<CGTmcRect> parts;
        int i;
        m_rect.remainingParts(parts, CGTmcRect(CGTmcCoord(position.m_x, position.m_y), m_halfSideLength));
        for (i = 0; i < parts.count(); i++) {
            if (parts[i].hasArea()) {
                const CGTmcRect &part = parts[i];
                m_coords->getInsideRectangle(part, storageIds, CGTmcCoordSort::eOutside);
            }
        }
        addUpdates(CTmcStorageIdUpdate::REMOVE, storageIds, updates);
        parts.clear();
        resizeIds(storageIds, 0, 0);
        m_rect.addedParts(parts, CGTmcRect(CGTmcCoord(position.m_x, position.m_y), m_halfSideLength));
        for (i = 0; i < parts.count(); i++) {
            if (parts[i].hasArea()) {
                const CGTmcRect &part = parts[i];
                m_coords->getInsideRectangle(part, storageIds, CGTmcCoordSort::eNone);
            }
        }
        addUpdates(CTmcStorageIdUpdate::INSERT, storageIds, updates);
    }
    m_rect = CGTmcRect(CGTmcCoord(position.m_x, position.m_y), m_halfSideLength);
    CTmcTask::onUpdate(updates);
}

int CGTmcVehicleDistanceFilter::isNear(int storageId, int end, CTmcStringList &reasons) const
{
    CHBTrace trace(&traceInfo);
    CTmcPosition position;
    hbMemset(&position, 0, sizeof(position));
    m_memory->readPosition(storageId, end, position);
    if (!position.isValid()) {
        if (trace.isEnabled(TRACE_LINES))
            reasons.append(CHBString(s_noCoordinates));
        return 0;
    }
    CTmcTarget target(position.m_x, position.m_y, position.m_code);
    int x = absolute(distanceX(m_reference, target));
    int y = absolute(distanceY(m_reference, target));
    if (x <= m_halfSideLength && y <= m_halfSideLength)
        return 1;
    if (trace.isEnabled(TRACE_LINES)) {
        CHBString reason;
        reason.format(s_distance, x, y, m_halfSideLength);
        reasons.append(reason);
    }
    return 0;
}

int CGTmcVehicleDistanceFilter::insert(int storageId)
{
    CHBTrace trace(&traceInfo);
    int isOnRoute = 0;
    m_memory->readOnRoute(storageId, isOnRoute);
    if (isOnRoute)
        return 1;
    CTmcPosition position;
    hbMemset(&position, 0, sizeof(position));
    m_memory->readPosition(storageId, 0, position);
    if (!position.m_x && !position.m_y) {
        hbMemset(&position, 0, sizeof(position));
        m_memory->readPosition(storageId, 1, position);
        if (!position.m_x && !position.m_y)
            return 1;
    }
    int isInserted = 0;
    CTmcStringList reasons;
    if ((!m_reference.m_x && !m_reference.m_y) || !m_isEnabled) {
        isInserted = 1;
    } else if (isNear(storageId, 0, reasons)) {
        isInserted = 1;
    } else if (isNear(storageId, 1, reasons)) {
        isInserted = 1;
    } else if (trace.isEnabled(TRACE_LINES)) {
        trace.info(s_notInserted);
        for (int i = 0; i < reasons.count(); i++)
            trace.info(s_reason, reasons[i].c_str());
    }
    m_coords->insert(storageId, 0);
    if (trace.isEnabled(TRACE_LINES)) {
        CTmcPosition start;
        CTmcPosition end;
        m_memory->readPosition(storageId, 0, start);
        m_memory->readPosition(storageId, 1, end);
        if (trace.isEnabled(TRACE_POSITIONS))
            trace.debug(s_inserted, storageId, m_reference.m_x, m_reference.m_y, start.m_x,
                        start.m_y, end.m_x, end.m_y);
    }
    return isInserted;
}

void CGTmcVehicleDistanceFilter::onUpdate(CTmcStorageIdUpdates &updates)
{
    if (!m_memory)
        return;
    CTmcStorageIdUpdates changes;
    for (int i = 0; i < updates.count(); i++) {
        CTmcStorageIdUpdate &update = updates[i];
        switch (update.type()) {
        case CTmcStorageIdUpdate::INSERT: {
            CTmcStorageIdUpdate inserted;
            inserted.setType(CTmcStorageIdUpdate::INSERT);
            for (int j = 0; j < update.count(); j++) {
                int storageId = update.storageId(j);
                if (insert(storageId))
                    inserted.append(storageId);
            }
            if (inserted.count() > 0)
                changes.append(inserted);
            break;
        }
        case CTmcStorageIdUpdate::UPDATE: {
            if (update.count() == 2) {
                CTmcStorageIdUpdate inserted;
                int from = update.storageId(0);
                int to = update.storageId(1);
                remove(from);
                changes.append(CTmcStorageIdUpdate(CTmcStorageIdUpdate::REMOVE, from, 0));
                if (insert(to)) {
                    inserted.append(to);
                    changes.append(CTmcStorageIdUpdate(CTmcStorageIdUpdate::INSERT, to, 0));
                }
            }
            break;
        }
        case CTmcStorageIdUpdate::REMOVE: {
            CTmcStorageIdUpdate removed(CTmcStorageIdUpdate::REMOVE, 0, 0);
            for (int j = 0; j < update.count(); j++) {
                int storageId = update.storageId(j);
                remove(storageId);
                changes.append(CTmcStorageIdUpdate(CTmcStorageIdUpdate::REMOVE, storageId, 0));
            }
            break;
        }
        }
    }
    CTmcTask::onUpdate(changes);
}
