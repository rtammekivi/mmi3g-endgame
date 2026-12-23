/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZdlPv=0x0807e414 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CGTmcNavDevCtrlC2Ei=0x080f90e4 _ZN15CGTmcNavDevCtrlD2Ev=0x080d4320 _ZN8CTmcTaskC2EP16CTmcSharedMemoryiPS_=0x080f92b0 _ZN8CTmcTaskD2Ev=0x080f9368 _ZN8CTmcTask8onUpdateER20CTmcStorageIdUpdates=0x080f9454 _ZN8CTmcTask13createStorageEiP15CTmcStorageBase=0x080f94a4 _ZN8CTmcTask8setStateEi=0x080f9504 _ZN8CTmcTask7refreshEv=0x080f9554 _ZN8CTmcTask9setRegionEiii=0x080f97e0 _ZN19CTmcReferenceSourceC2Ev=0x080f8f2c _ZN17CGTmcFilterVectorC1Ev=0x08d60ca0 _ZN17CGTmcFilterVectorD1Ev=0x0805f374 _ZTV15CGTmcSortVector=0x0983c118 _ZN15CGTmcSortVectorC1EiP11CPTmcConfigP16CTmcSharedMemoryiiP8CTmcTask=0x08d60cc0 _ZN15CGTmcSortVectorD1Ev=0x08d615e8 _ZN15CGTmcSortVectorD0Ev=0x08d61528 */
#include "CGTmcSortVector.h"
#include "CHBTrace.h"
#include "CTmcStorageIdUpdates.h"

enum { TRACE_WARNING = 32, TRACE_DEBUG = 64 };

extern const CHBTraceInfo traceUpdate __asm__("d_09d0f4b0");
extern const CHBTraceInfo traceInfo __asm__("d_09d0f4bc");
extern const char s_distanceUpdate[] __asm__("s_0983c490");
extern const char s_positionUpdate[] __asm__("s_0983c4b0");
extern const char s_insert[] __asm__("s_0983c4e0");
extern const char s_update[] __asm__("s_0983c500");
extern const char s_delete[] __asm__("s_0983c52c");
extern const char s_reassigned[] __asm__("s_0983c54c");

CGTmcSortVector::CGTmcSortVector(int country, CPTmcConfig *config, CTmcSharedMemory *memory, int priority,
                                 int minimumDistance, CTmcTask *parent)
    : CGTmcNavDevCtrl(minimumDistance), CTmcTask(memory, priority, parent)
{
    hbMemset(&m_lastReference, 0, sizeof(m_lastReference));
    m_lastRouteDistance = -1;
    config->createFilters((CTmcFilterList *)this, (CTmcSource *)memory, country);
}

CGTmcSortVector::~CGTmcSortVector()
{
    for (int i = count() - 1; i >= 0; i--)
        delete m_filters.at(i);
    clear();
}

void CGTmcSortVector::refresh()
{
    for (int i = count() - 1; i >= 0; i--)
        m_filters.at(i)->clear();
    CTmcTask::refresh();
}

void CGTmcSortVector::setState(int state)
{
    for (int i = 0; i < count(); i++)
        m_filters.at(i)->setContext(state);
    CTmcTask::setState(state);
}

CTmcStorageBase *CGTmcSortVector::find(int id)
{
    for (int i = 0; i < count(); i++) {
        if (m_filters.at(i)->position() == id)
            return m_filters.at(i);
    }
    return 0;
}

int CGTmcSortVector::insert(const int &storageId)
{
    int isInserted = 0;
    for (int i = 0; i < count(); i++) {
        if (m_filters.at(i)->isAssigned() && m_filters.at(i)->insert(storageId, (int)static_cast<CTmcReferenceSource *>(this)))
            isInserted = 1;
    }
    return isInserted;
}

void CGTmcSortVector::onRouteDistanceChanged(int distance)
{
    CHBTrace trace(&traceInfo);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_distanceUpdate);
    for (int i = 0; i < count(); i++) {
        int isChanged = m_filters.at(i)->update((int)static_cast<CTmcReferenceSource *>(this));
        m_filters.at(i)->onChanged(isChanged);
    }
    m_lastRouteDistance = distance;
}

void CGTmcSortVector::onReferenceChanged(const CTmcReferencePosition &position)
{
    CHBTrace trace(&traceInfo);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_positionUpdate);
    for (int i = 0; i < count(); i++) {
        if (m_filters.at(i)->update((int)static_cast<CTmcReferenceSource *>(this)))
            m_filters.at(i)->onChanged(1);
    }
    m_lastReference = position;
}

void CGTmcSortVector::onUpdate(CTmcStorageIdUpdates &updates)
{
    CHBTrace trace(&traceUpdate);
    if (!m_memory)
        return;
    for (int i = 0; i < updates.count(); i++) {
        CTmcStorageIdUpdate &update = updates[i];
        switch (update.type()) {
        case CTmcStorageIdUpdate::INSERT: {
            for (int j = 0; j < update.count(); j++) {
                int storageId = update.storageId(j);
                if (trace.isEnabled(TRACE_DEBUG))
                    trace.debug(s_insert, storageId);
                insert(storageId);
            }
            break;
        }
        case CTmcStorageIdUpdate::UPDATE: {
            if (update.count() == 2) {
                int from = update.storageId(0);
                int to = update.storageId(1);
                if (trace.isEnabled(TRACE_DEBUG))
                    trace.debug(s_update, from, to);
                erase(from);
                insert(to);
            }
            break;
        }
        case CTmcStorageIdUpdate::REMOVE: {
            for (int j = 0; j < update.count(); j++) {
                int storageId = update.storageId(j);
                if (trace.isEnabled(TRACE_DEBUG))
                    trace.debug(s_delete, storageId);
                erase(storageId);
            }
            break;
        }
        }
    }
    for (int i = 0; i < m_filters.count(); i++)
        m_filters.at(i)->onChanged(0);
    CTmcTask::onUpdate(updates);
}

void CGTmcFilterVector::set(int index, CTmcStorageBase *filter)
{
    if (isValid(index, 416))
        at(index) = filter;
}

CTmcStorageBase *CGTmcSortVector::createStorage(int id, CTmcStorageBase *window)
{
    CHBTrace trace(&traceInfo);
    CTmcStorageBase *filter = find(id);
    if (!filter)
        return 0;
    if (!window)
        return 0;
    int index = m_filters.indexOf(filter);
    if (!filter->isAssigned()) {
        if (index != -1) {
            m_filters.set(index, window);
            window->setAssigned(1);
            return filter;
        }
    } else {
        if (trace.isEnabled(TRACE_WARNING))
            trace.notice(s_reassigned, filter->position());
        return 0;
    }
    return CTmcTask::createStorage(id, window);
}
