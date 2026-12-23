/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN20CGMapObjectSelectionC1Ev=0x08d32a78 _ZN16CGMapNameHitListD1Ev=0x081117ac _ZN7CHBListIP9CGMapNameE6resizeEiRKS1_=0x080774b0 pthread_mutex_lock=0x0804c770 pthread_mutex_unlock=0x0804bd28 */
#define MAPNAME_FILE "s_099fe8b0"
#include "CGMapNameHit.h"
#include "CGMapNameCollection.h"
#include "CGMapNameManager.h"

template <> void CHBList<CGMapName *>::resize(int n, CGMapName *const &value);

extern const CHBTraceInfo traceSelectPoi __asm__("d_09d85a60");
extern const char s_099ff084[] __asm__("s_099ff084");
extern const char s_099ff0f8[] __asm__("s_099ff0f8");
extern const char s_099ff118[] __asm__("s_099ff118");
extern const char s_099ff124[] __asm__("s_099ff124");

static inline int areSet(int low, int high)
{
    int isLowSet = low != 0;
    int isHighSet = high != 0;
    return isLowSet & isHighSet;
}

int CGMapNameManager::selectPoi(CGMapNameDrawContext *context, int globalHigh, int globalLow, unsigned long long tile, unsigned short element,
                                int x, int y, int kind, unsigned short subKind, int isAreaSelected)
{
    CHBTrace trace(&traceSelectPoi);
    if (trace.isEnabled(8))
        trace.info(s_099ff084, (int)(tile >> 32), (int)tile, element, globalHigh, globalLow, x, y, kind, subKind);
    pthread_mutex_lock((int *)&m_mutex);
    int isFound = 0;
    if (!tile && (x || y)) {
        tile = 1;
        element = 1;
    }
    SGMapNamePoint found(0, 0);
    m_selection.m_type = KindNone;
    *m_pending = globalHigh;
    *m_finished = globalLow;
    m_selection.m_tile = 0;
    int hasElement = element != 0;
    int hasTile = tile != 0;
    if ((hasElement & hasTile) || m_collection->findPoi(globalHigh, globalLow, element, tile, found)) {
        trace.info(s_099ff0f8);
        CGMapNameIcon *icon = (CGMapNameIcon *)m_names[CategoryPoi].m_first;
        while (icon) {
            if ((!(tile == 1 && element == 1) && icon->isElement(tile, element)) ||
                (areSet(globalLow, globalHigh) && globalLow == icon->m_globalLow && globalHigh == icon->m_globalHigh)) {
                if (m_state == StatePoi) {
                    m_items.resize(0, 0);
                    m_selectedItem = -1;
                    m_1536 = 0;
                }
                m_isStateChanged = m_state != StateTarget;
                m_state = StateTarget;
                m_requestedState = StateTarget;
                m_isSelectionChanged = 1;
                m_selection.m_element = element;
                m_selection.m_tile = tile;
                (SGMapNamePoint &)m_selection.m_12 = icon->m_geoPosition;
                m_selection.m_type = 0;
                m_selection.m_28 = globalLow;
                m_selection.m_32 = globalHigh;
                if (icon->container()) {
                    (SGMapNamePoint &)m_selection.m_12 = found;
                    m_selection.m_type = 7;
                }
                if (m_listener) {
                    CGMapObjectSelection selection;
                    if (icon->collectNames(&selection, SGMapNamePoint(0, 0), context, (CGMapNameIds *)m_collection)) {
                        if (isAreaSelected) {
                            selection.m_kind = 3;
                            selectArea(selection, m_listener, 0);
                        } else {
                            respond(selection, m_listener, 0);
                        }
                    }
                }
                isFound = 1;
                break;
            }
            icon = (CGMapNameIcon *)icon->m_next;
        }
        trace.info(s_099ff118, icon);
        if (!icon && element && tile) {
            trace.info(s_099ff124, x, y);
            m_selection.m_element = element;
            m_selection.m_tile = tile;
            ((SGMapNamePoint &)m_selection.m_12).set(x, y);
            m_selection.m_28 = globalLow;
            m_selection.m_32 = globalHigh;
            m_selection.m_36 = kind;
            m_selection.m_40 = subKind;
            m_selection.m_type = KindNone;
            m_isStateChanged = m_state != StateTarget;
            m_isSelectionChanged = 1;
            m_state = StateTarget;
            m_requestedState = StateTarget;
            pthread_mutex_unlock((int *)&m_mutex);
            return 1;
        }
    }
    if (!*m_pending) {
        m_isStateChanged = m_state != StateNone;
        m_requestedState = StateNone;
        m_isSelectionChanged = 1;
        isFound = 1;
    } else {
        SGMapNamePoint point(0, 0);
        if (m_selection.m_type == KindNone && m_collection->findPoi(*m_pending, *m_finished, m_selection.m_element, m_selection.m_tile, point)) {
            m_isSelectionChanged = 1;
            isFound = 1;
        } else if (m_selection.m_type != KindNone || m_target.m_type != KindNone) {
            m_isSelectionChanged = 1;
            isFound = 1;
        }
        State state = m_state;
        m_requestedState = StateTarget;
        m_state = StateTarget;
        m_isStateChanged = state != StateTarget;
    }
    pthread_mutex_unlock((int *)&m_mutex);
    return isFound;
}
