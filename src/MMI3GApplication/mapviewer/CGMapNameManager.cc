/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c memcpy=0x08049910 __fpscr_values=0x09a61230 _ZN21SGMapSelectionRequestC1ERKS_=0x092866b0 _ZN21SGMapSelectionRequestC1ENS_4KindEP22CGMapSelectionListeneriRK22SGMapSelectionPosition=0x092866f8 _ZN16SGMapSelectionIdC1ERKS_=0x09286674 _ZN16SGMapSelectionIdC1EP22CGMapSelectionListeneri=0x0928669e _ZN7CHBListI21SGMapSelectionRequestE6insertEiiPKS0_=0x0928fa10 */
#define MAPNAME_FILE "s_099fe000"
#include "CGMapNameManager.h"

extern const CHBTraceInfo traceSetTMCSelectionState __asm__("d_09d85a3c");
extern const CHBTraceInfo traceSetPOISelectionState __asm__("d_09d85ab4");

void CGMapNameManager::releaseNames(CGMapNameDrawContext *context)
{
    for (int i = 0; i != TypeCount; i++) {
        CGMapName *name = m_names[i].first();
        if (name) {
            CGMapName *next;
            do {
                name->release(context);
                next = name->m_next;
                name = next;
            } while (next);
        }
    }
}

void CGMapNameManager::printPlacedNames(int mask)
{
    for (int i = 0; i < TypeCount; i++) {
        int bit = 1 << i;
        if (mask & bit) {
            for (CGMapName *name = m_names[i].first(); name; name = name->m_next)
                name->trace();
        }
    }
}

void CGMapNameManager::clearNames()
{
    for (int i = TypeCount - 1; i >= 0; i--)
        m_names[i].clear();
}

void CGMapNameManager::releaseNames(CGMapNameDrawContext *context, int category)
{
    CGMapName *name = m_names[category].first();
    if (name) {
        CGMapName *next;
        do {
            name->release(context);
            next = name->m_next;
            name = next;
        } while (next);
    }
}

void CGMapNameManager::resetImages()
{
    for (int i = 0; i != TypeCount; i++) {
        CGMapName *name = m_names[i].first();
        if (name) {
            CGMapName *next;
            do {
                name->resetImages(m_device);
                next = name->m_next;
                name = next;
            } while (next);
        }
    }
}

CGMapNameIconContainer *CGMapNameManager::findOpenContainer()
{
    for (CGMapName *name = m_names[CategoryPoi].m_first; name; name = name->m_next) {
        CGMapNameIconContainer *container = (CGMapNameIconContainer *)((CGMapNameIcon *)name)->container();
        if (container && container->isOpen())
            return container;
    }
    return 0;
}

int CGMapNameManager::clearRoutes()
{
    int isChanged = 0;
    if (m_state == StateRoute && m_selectedItem < m_items.count() - 1 && m_listener) {
        m_isSelectionChanged = 1;
        setSelectedItem(++m_selectedItem);
        notifySelection(m_listener);
        isChanged = 1;
    }
    return isChanged;
}

int CGMapNameManager::clearTraffic()
{
    *m_pending = 0;
    *m_finished = 0;
    if (m_isContainerOpen) {
        if (m_containerItem > 0) {
            m_containerItem--;
            m_isSelectionChanged = 1;
            notifySelection(m_listener);
            return 1;
        }
    } else if (m_state == StatePoi && m_selectedItem > 0 && m_listener) {
        --m_selectedItem;
        m_isSelectionChanged = 1;
        setSelectedItem(m_selectedItem);
        notifySelection(m_listener);
        return 1;
    }
    return 0;
}

int CGMapNameManager::clearAll()
{
    *m_pending = 0;
    *m_finished = 0;
    if (m_isContainerOpen) {
        CGMapNameIconContainer *container = findOpenContainer();
        if (container && container->iconCount() - 1 > m_containerItem) {
            m_containerItem++;
            m_isSelectionChanged = 1;
            notifySelection(m_listener);
            return 1;
        }
    } else if (m_state == StatePoi && m_selectedItem < m_items.count() - 1 && m_listener) {
        m_isSelectionChanged = 1;
        setSelectedItem(++m_selectedItem);
        notifySelection(m_listener);
        return 1;
    }
    return 0;
}

int CGMapNameManager::setPriority(int isSelected, const SGMapSelectionCircle &circle)
{
    CHBTrace trace(&traceSetTMCSelectionState);
    State state = isSelected ? StateRoute : StateNone;
    int isChanged = state != m_state;
    m_circle = circle;
    if (state == StateRoute)
        m_distance = (unsigned)(circle.m_radius * circle.m_radius);
    if (isChanged) {
        m_isStateChanged = 1;
        m_isSelectionChanged = 1;
        m_requestedState = state;
    }
    return isChanged;
}

int CGMapNameManager::setStyle(int &isSelected, const SGMapSelectionCircle &circle)
{
    CHBTrace trace(&traceSetPOISelectionState);
    State state;
    if (isSelected)
        state = StatePoi;
    else
        state = StateNone;
    *m_pending = 0;
    *m_finished = 0;
    int isChanged = state != m_state;
    m_circle = circle;
    if (state == StatePoi)
        m_distance = (unsigned)(circle.m_radius * circle.m_radius);
    if (isChanged) {
        m_isStateChanged = 1;
        m_isSelectionChanged = 1;
        m_requestedState = state;
    }
    isSelected = m_requestedState != StateNone;
    return isChanged;
}

SGMapSelectionRequest::SGMapSelectionRequest(const SGMapSelectionRequest &other)
    : m_kind(other.m_kind), m_id(other.m_id), m_position(other.m_position)
{
}

SGMapSelectionRequest::SGMapSelectionRequest(Kind kind, CGMapSelectionListener *listener, int request, const SGMapSelectionPosition &position)
    : m_kind(kind), m_id(listener, request), m_position(position)
{
}

void CGMapNameManager::removeSelection(CGMapSelectionListener *listener)
{
    SGMapSelectionPosition position = {0, 0};
    m_requests.add(SGMapSelectionRequest(SGMapSelectionRequest::KindClear, listener, 0, position));
}

void CGMapNameManager::insertSelection(CGMapSelectionListener *listener, int id, const SGMapSelectionPosition &position)
{
    m_requests.add(SGMapSelectionRequest(SGMapSelectionRequest::KindSelect, listener, id, position));
}
