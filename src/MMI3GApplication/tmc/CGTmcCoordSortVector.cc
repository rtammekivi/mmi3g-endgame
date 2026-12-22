/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZTV20CGTmcCoordSortVector=0x0983c610 _ZN20CGTmcCoordSortVectorC1EP16CTmcSharedMemory=0x08d62f84 _ZN18CGTmcCoordSortListC1Ei=0x08d62990 _ZN18CGTmcStorageIdListC1Ei=0x08d629d4 _ZN14CGTmcIntVectorC1Ev=0x08099b5c _ZN13CTmcStorageIdC1Eii=0x080f8fb8 _ZN13CTmcStorageIdD1Ev=0x080f8ff4 _ZN14CGTmcCoordSortC1Eiii=0x08d63aac _ZN14CGTmcCoordSortC1EP16CTmcSharedMemoryji=0x08d63ad4 _ZN19CTmcStorageIdUpdateC1Eiii=0x080f8880 _ZN10CTmcIdListD1Ev=0x0804d504 */
#include "CGTmcCoordSortVector.h"
#include "CHBTrace.h"

enum { TRACE_LINES = 8, TRACE_DEBUG = 64 };
enum { eMaximumMessages = 1000, eMaximumFree = 100 };

extern const CHBTraceInfo traceInfo __asm__("d_09d0f4c8");
extern const char s_coord[] __asm__("s_0983c63c");
extern const char s_insideRectangle[] __asm__("s_0983c678");
extern const char s_rectAndType[] __asm__("s_0983c68c");
extern const char s_outsideRectangle[] __asm__("s_0983c6a8");
extern const char s_rect[] __asm__("s_0983c6c0");
extern const char s_remove[] __asm__("s_0983c6cc");
extern const char s_coordNotFound[] __asm__("s_0983c6ec");
extern const char s_storageIdNotFound[] __asm__("s_0983c728");
extern const char s_insert[] __asm__("s_0983c760");

void CGTmcCoordSortVector::traceCoord(const CGTmcCoordSort &coord) const
{
    CHBTrace trace(&traceInfo);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_coord, coord.storageId(), coord.x(), coord.y(), coord.updateType());
}

int CGTmcCoordSortVector::resetUpdateTypes(CTmcStorageIdUpdates &updates)
{
    int count = 0;
    for (int i = 0; i < m_coords.count(); i++) {
        CGTmcCoordSort &coord = m_coords.at(i);
        if (coord.updateType()) {
            coord.setUpdateType(CGTmcCoordSort::eNone);
            count++;
            updates.append(CTmcStorageIdUpdate(CTmcStorageIdUpdate::INSERT, coord.storageId(), 0));
        }
    }
    return count;
}

void CGTmcCoordSortVector::traceRange(int first, int last)
{
    CHBTrace trace(&traceInfo);
    if (trace.isEnabled(TRACE_LINES)) {
        for (int i = first; i < last; i++) {
            if (i > 0 && i < m_coords.count())
                traceCoord(m_coords.at(i));
        }
    }
}

CGTmcCoordSortVector::CGTmcCoordSortVector(CTmcSharedMemory *memory) : m_coords(0), m_storageIds(0)
{
    m_coords.reserve(eMaximumMessages);
    m_storageIds.reserve(eMaximumMessages);
    m_xCoords.reserve(eMaximumMessages);
    m_free.reserve(eMaximumFree);
    m_memory = memory;
}

int CGTmcCoordSortVector::getInsideRectangle(const CGTmcRect &rect, CGTmcFoundIds &storageIds, int updateType)
{
    CHBTrace trace(&traceInfo);
    int count = 0;
    trace.info(s_insideRectangle);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_rectAndType, rect.toString().c_str(), updateType);
    for (int i = 0; i < m_coords.count(); i++) {
        CGTmcCoordSort &coord = m_coords.at(i);
        traceCoord(coord);
        if (coord.x() > rect.topRight().x())
            break;
        if (coord.x() >= rect.bottomLeft().x() && updateType != coord.updateType() && rect.contains(coord)) {
            coord.setUpdateType(updateType);
            storageIds.append(coord.storageId());
            count++;
        }
    }
    return count;
}

int CGTmcCoordSortVector::getOutsideRectangle(const CGTmcRect &rect, CGTmcFoundIds &storageIds)
{
    CHBTrace trace(&traceInfo);
    int count = 0;
    trace.info(s_outsideRectangle);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_rect, rect.toString().c_str());
    for (int i = 0; i < m_coords.count(); i++) {
        CGTmcCoordSort &coord = m_coords.at(i);
        traceCoord(coord);
        if (coord.updateType() != CGTmcCoordSort::eOutside && rect.isOutside(coord)) {
            coord.setUpdateType(CGTmcCoordSort::eOutside);
            count++;
            storageIds.append(coord.storageId());
        }
    }
    return count;
}

int CGTmcCoordSortVector::remove(const int &storageId)
{
    CHBTrace trace(&traceInfo);
    if (!m_memory)
        return 0;
    int position = m_storageIds.find(CTmcStorageId(storageId, 0));
    if (position != -1) {
        int index = m_storageIds.at(position).index();
        const int &x = m_xCoords.at(index);
        int sorted = m_coords.find(CGTmcCoordSort(x, 0, storageId));
        if (sorted != -1) {
            source()->erased(storageId, CHBString(s_remove));
            m_coords.remove(sorted, sorted);
            m_storageIds.remove(position, position);
            m_free.append(index);
            return 1;
        }
        if (trace.isEnabled(TRACE_DEBUG)) {
            const int &foundX = m_xCoords.at(position);
            trace.debug(s_coordNotFound, foundX, storageId, position);
        }
    } else if (trace.isEnabled(TRACE_DEBUG)) {
        trace.debug(s_storageIdNotFound, storageId);
    }
    return 0;
}

int CGTmcCoordSortVector::insert(const int &storageId, int updateType)
{
    if (!m_memory)
        return 0;
    int index = -1;
    if (m_free.count()) {
        index = m_free.first();
        m_free.removeFirst();
    }
    CGTmcCoordSort coord(m_memory, storageId, updateType);
    if (index != -1) {
        m_xCoords.at(index) = coord.x();
    } else {
        index = m_xCoords.count();
        m_xCoords.append(coord.x());
    }
    int isInserted = 0;
    CTmcStorageId id(storageId, index);
    if (m_storageIds.insert(id)) {
        if (m_coords.insert(coord)) {
            isInserted = 1;
            source()->inserted(storageId, CHBString(s_insert));
        } else {
            m_xCoords.remove(index, index);
            int position = m_storageIds.find(CTmcStorageId(storageId, index));
            if (position != -1)
                m_storageIds.remove(position, position);
        }
    }
    return isInserted;
}
