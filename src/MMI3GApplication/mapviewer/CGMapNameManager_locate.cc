/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN7CHBListI16SGMapNameElementE6resizeEiRKS0_=0x0928fc80 */
#define MAPNAME_FILE "s_099fe8b0"
#define CHBSTRING_IMPL
#include "CNavLocation.h"
#include "CGMapNameCollection.h"
#include "CGMapNameManager.h"

template <> void CHBList<SGMapNameElement>::resize(int n, const SGMapNameElement &value);

extern const CHBTraceInfo traceSelectElementByLocationDescription __asm__("d_09d85a9c");
extern const char s_099ff3f8[] __asm__("s_099ff3f8");
extern const char s_099ff414[] __asm__("s_099ff414");

int CGMapNameManager::selectElement(const CNavLocation &location, int kind, CGMapNameElements *elements)
{
    CHBTrace trace(&traceSelectElementByLocationDescription);
    int isFound;
    *m_pending = 0;
    *m_finished = 0;
    isFound = 0;
    elements->removeAll();
    m_selection.m_type = KindNone;
    *(CNavLocation *)m_1240 = location;
    if (kind == 3) {
        CHBString street;
        if (location.getStreet(street)) {
            trace.info(s_099ff3f8, street.c_str());
            CGMapName *name = find(street, 3);
            if (name) {
                m_selection.m_20 = name->id();
                m_selection.m_type = 1;
            }
        }
        m_collection->findStreet(location, elements);
        isFound = elements->count() > 0;
    }
    if (kind == 4) {
        CHBString town;
        if (location.getCrossing(town) || location.getTown(town)) {
            trace.info(s_099ff414, town.c_str());
            CGMapNameIcon *icon = (CGMapNameIcon *)find(town, 4);
            if (icon) {
                m_selection.m_element = icon->m_element;
                m_selection.m_tile = icon->m_tile;
                m_selection.m_20 = icon->id();
                (SGMapNamePoint &)m_selection.m_12 = icon->m_geoPosition;
                m_selection.m_type = 2;
            } else {
                SGMapNameSource *city = m_collection->findCity(town);
                if (city) {
                    m_selection.m_element = city->m_element;
                    m_selection.m_tile = city->m_tile;
                    m_selection.m_20 = city->m_id;
                    (SGMapNamePoint &)m_selection.m_12 = city->m_position;
                    m_selection.m_type = 2;
                }
            }
        }
    }
    if (m_selection.m_type != KindNone || m_target.m_type != KindNone) {
        State state = m_state;
        m_requestedState = (State)3;
        m_state = (State)3;
        m_isStateChanged = state != 3;
        m_isSelectionChanged = 1;
        isFound = 1;
    }
    return isFound;
}
