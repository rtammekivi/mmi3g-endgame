/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN20CGMapObjectSelectionC1Ev=0x08d32a78 _ZN16CGMapNameHitListD1Ev=0x081117ac _ZN7CHBListIP9CGMapNameE6resizeEiRKS1_=0x080774b0 pthread_mutex_lock=0x0804c770 pthread_mutex_unlock=0x0804bd28 */
#define MAPNAME_FILE "s_099fe8b0"
#include "CGMapNameHit.h"
#include "CGMapNameCollection.h"
#include "CGMapNameManager.h"

template <> void CHBList<CGMapName *>::resize(int n, CGMapName *const &value);


int CGMapNameManager::selectNearest(CGMapProjection *projection, CGMapViewSurface &surface, const SGMapNamePoint &position, int size, unsigned kinds)
{
    int isChanged = 0;
    m_isSelectionChanged = 1;
    *m_pending = 0;
    *m_finished = 0;
    if (m_state == StatePoi) {
        m_items.resize(0, 0);
        m_selectedItem = -1;
        m_isStateChanged = 1;
        m_1536 = 0;
        isChanged = 1;
    }
    CGMapObjectSelection selection;
    collectArea(projection, 0, selection, position, SGMapNameSize(size, size), surface, kinds, 0);
    int i = selection.m_hits.count();
    int nearest = 10000;
    int index = -1;
    while (--i >= 0) {
        int distance = selection.m_hits[i].m_longitude > selection.m_0[0];
        int y = selection.m_hits[i].m_latitude > selection.m_0[1];
        if (distance < 0)
            distance = -distance;
        int height = y;
        if (y < 0)
            height = -y;
        if (distance < height)
            distance = height;
        if (distance < nearest) {
            nearest = distance;
            index = i;
        }
    }
    pthread_mutex_lock((int *)&m_mutex);
    if (m_listener) {
        if (index >= 0) {
            m_isSelectionChanged = 1;
            m_isStateChanged = m_state != StateTarget;
            m_state = StateTarget;
            m_requestedState = StateTarget;
            m_selection.clear();
            if (selection.m_hits[index].m_type == 6) {
                (SGMapNamePoint &)m_selection.m_12 = SGMapNamePoint(selection.m_hits[index].m_longitude, selection.m_hits[index].m_latitude);
                m_selection.m_type = 6;
                CGMapObjectSelection nearestSelection;
                nearestSelection.add(selection.m_hits[index]);
                nearestSelection.m_kind = 3;
                selectArea(nearestSelection, m_listener, 0);
            }
            if (selection.m_hits[index].m_type == 0) {
                m_selection.m_element = selection.m_hits[index].m_element;
                m_selection.m_tile = selection.m_hits[index].m_tile;
                (SGMapNamePoint &)m_selection.m_12 = SGMapNamePoint(selection.m_hits[index].m_longitude, selection.m_hits[index].m_latitude);
                m_selection.m_type = selection.m_hits[index].m_type;
                CGMapObjectSelection nearestSelection;
                nearestSelection.add(selection.m_hits[index]);
                nearestSelection.m_kind = 3;
                selectArea(nearestSelection, m_listener, 0);
            }
            if (selection.m_hits[index].m_type == 3) {
                m_selection.m_element = selection.m_hits[index].m_element;
                m_selection.m_category = selection.m_hits[index].m_id;
                (SGMapNamePoint &)m_selection.m_12 = SGMapNamePoint(selection.m_hits[index].m_longitude, selection.m_hits[index].m_latitude);
                m_selection.m_type = selection.m_hits[index].m_type;
                CGMapObjectSelection nearestSelection;
                nearestSelection.add(selection.m_hits[index]);
                nearestSelection.m_kind = 3;
                selectArea(nearestSelection, m_listener, 0);
            }
            if (selection.m_hits[index].m_type == 4) {
                m_selection.m_element = selection.m_hits[index].m_element;
                m_selection.m_category = selection.m_hits[index].m_id;
                (SGMapNamePoint &)m_selection.m_12 = SGMapNamePoint(selection.m_hits[index].m_longitude, selection.m_hits[index].m_latitude);
                m_selection.m_type = selection.m_hits[index].m_type;
                CGMapObjectSelection nearestSelection;
                nearestSelection.add(selection.m_hits[index]);
                nearestSelection.m_kind = 3;
                selectArea(nearestSelection, m_listener, 0);
            }
            isChanged = 1;
        } else {
            if (m_selection.m_element || m_selection.m_tile) {
                m_isSelectionChanged = 1;
                m_isStateChanged = 1;
                isChanged = 1;
                m_selection.clear();
            } else {
                (SGMapNamePoint &)m_selection.m_12 = SGMapNamePoint(0, 0);
                if ((m_target.m_element && m_target.m_tile) || !((SGMapNamePoint &)m_target.m_12).isEmpty())
                    isChanged = 1;
            }
            m_state = StateNone;
            CGMapObjectSelection empty;
            m_listener->selected(empty);
        }
    }
    pthread_mutex_unlock((int *)&m_mutex);
    return isChanged;
}
