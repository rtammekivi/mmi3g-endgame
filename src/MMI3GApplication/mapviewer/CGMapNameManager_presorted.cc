/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 _ZN13CGMapNameIconC1Ev=0x0929d838 _ZN21CGMapNameIconWithTextC1EP15SGMapNameSource=0x0929a3f8 _ZN13CGMapNameAreaC1Ev=0x0929f9c0 */
#define MAPNAME_FILE "s_099fe8b0"
#include "CGMapNameArea.h"
#include "CGMapNameCollection.h"
#include "CGMapNameIconWithText.h"
#include "CGMapNameManager.h"

extern const CHBTraceInfo traceFindPresortedGDBPointName __asm__("d_09d85a84");
extern const CHBTraceInfo traceFindPresortedPointName __asm__("d_09d85ae4");

inline void CGMapNameManager::markSource(const SGMapNameSource &source, int isPlaced)
{
    m_collection->markSource(source, isPlaced);
}

void CGMapNameManager::placeLandmark(CGMapNameContext *view, const SGMapNameSource &source, int type)
{
    CHBTrace trace(&traceFindPresortedGDBPointName);
    if (m_visibleKinds[type]) {
        CGMapNameIcon *icon = new CGMapNameIcon;
        if (icon) {
            icon->m_type = type;
            icon->set(view, source);
            if (icon->place(view, 0, *m_drawnTypes, m_modes[type], 0) && addName(icon, type)) {
                markSource(source, 1);
            } else {
                delete icon;
                markSource(source, 0);
            }
        }
    }
}

CGMapNameIconWithText *CGMapNameManager::placeCity(CGMapNameContext *view, SGMapNameSource *source, int isSelected, int isChecked)
{
    CGMapNameIconWithText *name = 0;
    CHBTrace trace(&traceFindPresortedPointName);
    if (!m_visibleKinds[4])
        return 0;
    SGMapCollisionState &state = collisionState();
    int areSignsPlaced = 0;
    if (isChecked) {
        if (!isSelected)
            areSignsPlaced = 1;
    }
    state.setSignsPlaced(areSignsPlaced);
    if (hasKind(m_updatedKinds, 4)) {
        name = (CGMapNameIconWithText *)m_names[4].find(source->m_id);
        if (name && name->isShown())
            return name;
        if (name && name->show(view, (int)validator(), *source, m_changes, m_device, m_modes[4], *m_drawnTypes, 1) && addName(name, 4, 0))
            markSource(*source, 1);
        else
            name = 0;
    }
    int isMissing = !name;
    if (isMissing & hasInt(m_newKinds, 4)) {
        if ((name = new CGMapNameIconWithText(source))) {
            name->m_type = 4;
            name->m_flag4 = isSelected;
            name->setText(view, *source);
            if (name->placeText(view, (int)validator(), m_device, 0, *m_drawnTypes, m_modes[4], 0, 1) && addName(name, 4)) {
                markSource(*source, 1);
            } else {
                delete name;
                markSource(*source, 0);
                name = 0;
            }
        }
    }
    collisionState().m_areSignsPlaced = 1;
    return name;
}

void CGMapNameManager::placeArea(CGMapNameContext *view, SGMapNameAreaSource *source)
{
    if (!m_modes[5] && m_visibleKinds[5]) {
        int isPlaced = 0;
        CGMapNameArea *name = (CGMapNameArea *)m_names[5].find(source->m_id);
        if (hasKind(m_updatedKinds, 5) && name)
            isPlaced = name->update(view, m_device, m_changes, m_modes[5]) && addName(name, 5, 0);
        if (hasKind(m_newKinds, 5) && !isPlaced) {
            int isReused = !((SGMapNameKindFlags &)m_updatedKinds).m_hasAreas && name;
            if (isReused && name->releaseOutside(view, m_device, m_modes[5])) {
                addName(name, 5, 0);
            } else {
                int isNew = 0;
                if (!name) {
                    name = new CGMapNameArea;
                    isNew = 1;
                    if (!name)
                        return;
                }
                name->set(source);
                if (name->addElements(view, m_collection, m_modes[5]) && (!isNew || m_names[5].append(name)))
                    showName(name);
                else if (isNew)
                    delete name;
            }
        }
    }
}
