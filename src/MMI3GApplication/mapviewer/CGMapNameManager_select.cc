/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN20CGMapObjectSelectionC1Ev=0x08d32a78 _ZN20CGMapObjectSelectionC1ERKS_=0x08d328bc _ZN16CGMapNameHitListD1Ev=0x081117ac _ZN13CGMapNameRectC1ERK14SGMapNamePointRK13SGMapNameSize=0x080bc2a0 _ZN7CHBListIP9CGMapNameEixEi=0x0805f3e4 */
#define MAPNAME_FILE "s_099fe8b0"
#include "CGMapNameHit.h"
#include "CGMapNameManager.h"
#include "CGMapNameTopTargetTMC.h"

template <> CGMapName *&CHBList<CGMapName *>::operator[](int index);

struct SGMapSignTypes {
    int m_types[2];
};

extern const SGMapSignTypes signTypes __asm__("d_099fe90c");
extern const char s_099fee48[] __asm__("d_099fee48");

inline int CGMapNameTopTargetTMC::isSelected(const SGMapNameKey &key) const
{
    return m_id == key.m_category && (m_id || m_index == key.m_number);
}

void CGMapNameManager::findSelected(const SGMapNameKey &key, CGMapNameIcon *&icon, CGMapNameIconContainer *&container, CGMapNameTopTargetTMC *&target,
                                    CGMapNameTopTargetTMC *&sign, CGMapName *&city, CGMapName *&street, int &item)
{
    icon = 0;
    target = 0;
    sign = 0;
    item = -1;
    if (key.isIcon() || key.m_type == 6) {
        CGMapNameIcon *name = (CGMapNameIcon *)m_names[CategoryPoi].m_first;
        while (name) {
            CGMapNameIconContainer *box = (CGMapNameIconContainer *)name->container();
            if (box) {
                if (!container) {
                    if (!key.m_tile && !key.m_element) {
                        if (box->m_geoPosition == (const SGMapNamePoint &)key.m_12)
                            container = box;
                    } else if (key.m_tile == 1 && key.m_element == 1) {
                        item = box->indexOf(key.m_32, key.m_28);
                        if (item >= 0)
                            container = box;
                    } else {
                        item = box->indexOf(key.m_tile, key.m_element);
                        if (item >= 0)
                            container = box;
                    }
                }
            } else {
                if (name->m_element == key.m_element && name->m_tile == key.m_tile && name->m_tile != 1) {
                    icon = name;
                    container = 0;
                    break;
                }
                if (key.m_32 && key.hasLow(name->m_globalLow) && key.m_32 == name->m_globalHigh) {
                    icon = name;
                    container = 0;
                    break;
                }
            }
            name = (CGMapNameIcon *)name->m_next;
        }
    }
    if (key.m_type == 3) {
        SGMapSignTypes types = signTypes;
        for (unsigned i = 0; (!target) & (i < 2); i++) {
            target = (CGMapNameTopTargetTMC *)m_names[types.m_types[i]].m_first;
            while (target && !(target->m_id == key.m_category && target->m_index == key.m_element && target->m_geoPosition == (const SGMapNamePoint &)key.m_12))
                target = (CGMapNameTopTargetTMC *)target->m_next;
        }
    }
    if (key.m_type == 4) {
        sign = (CGMapNameTopTargetTMC *)m_names[9].m_first;
        while (sign && !sign->isSelected(key))
            sign = (CGMapNameTopTargetTMC *)sign->m_next;
    }
    if (key.m_type == 2) {
        city = m_names[4].m_first;
        while (city && city->id() != key.m_20)
            city = city->m_next;
    }
    if (key.m_type == 1) {
        street = m_names[3].m_first;
        while (street && street->id() != key.m_20)
            street = street->m_next;
    }
}

void CGMapNameManager::selectNamed(CGMapSelectionListener *const listener, int request)
{
    CGMapName *name = 0;
    CGMapNameIconContainer *container = 0;
    CGMapObjectSelection selection;
    CGMapNameHitList &hits = selection.m_hits;
    hits.insert(0, CGMapNameHit(s_099fee48));
    selection.m_poiIndex = 0;
    if (m_isContainerOpen) {
        CGMapNameIconContainer *open = findOpenContainer();
        if (open)
            name = open->iconAt(m_containerItem);
    } else {
        int item = -1;
        CGMapNameTopTargetTMC *target = 0;
        CGMapNameTopTargetTMC *sign = 0;
        CGMapNameIcon *icon = 0;
        CGMapName *city = 0;
        CGMapName *street = 0;
        findSelected(m_target, icon, container, target, sign, city, street, item);
        name = icon;
    }
    if (name) {
        name->collectNames(&selection, SGMapNamePoint(0, 0), m_device, (CGMapNameIds *)m_collection);
        selection.m_kind = 0;
        selectArea(selection, listener, request);
    } else {
        listener->notFound(request, selection);
    }
}

void CGMapNameManager::notifySelection(CGMapSelectionListener *listener)
{
    if (m_state == StateNone) {
        CGMapObjectSelection selection;
        listener->selected(selection);
    } else if (m_selectedItem < m_items.count() && m_selectedItem >= 0) {
        CGMapName *name = m_items[m_selectedItem];
        if (name) {
            CGMapObjectSelection selection;
            if (name->collectNames(&selection, SGMapNamePoint(0, 0), m_device, (CGMapNameIds *)m_collection))
                selection.m_hits[0].m_isSelected = m_selectedItem;
            selection.m_0[2] = m_items.count();
            selection.m_selectedItem = m_selectedItem;
            if (m_state == StateRoute) {
                selection.m_kind = 4;
                selectTmc(selection, listener, 0);
            } else {
                selection.m_kind = 3;
                selectArea(selection, listener, 0);
            }
        }
    }
}
