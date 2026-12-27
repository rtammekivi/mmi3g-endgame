/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 _ZN13CGMapNameIconC1Ev=0x0929d838 _ZN21CGMapNameIconWithTextC1EP15SGMapNameSource=0x0929a3f8 _ZN13CGMapNameAreaC1Ev=0x0929f9c0 _ZN13CGMapNameLineC1EP19SGMapNameLineSource=0x09295bec */
#define MAPNAME_FILE "s_099fe8b0"
#include "CGMapNameArea.h"
#include "CGMapNameCollection.h"
#include "CGMapNameIconWithText.h"
#include "CGMapNameLine.h"
#include "CGMapNameManager.h"

class CGMapStyleHandler {
public:
    unsigned maximumCount(int category) const { return m_maximumCounts[category]; }

    int m_0[386];
    unsigned m_maximumCounts[13];
};

extern const CHBTraceInfo traceFindPresortedGDBPointName __asm__("d_09d85a84");
extern const CHBTraceInfo traceFindPresortedPointName __asm__("d_09d85ae4");
extern const CHBTraceInfo traceFindPresorted __asm__("d_09d85afc");
extern const CHBTraceInfo traceFindPresortedLineName __asm__("d_09d85ad8");
extern const char textFoundPosition[] __asm__("s_099fe8a0");
extern const char textType[] __asm__("s_099fe874");

static inline bool lacksKind(unsigned kinds, int kind) { return !((kinds >> kind) & 1); }

static inline int isMissing(int value) { return !value; }

static inline int hasEarlierName(const CGMapNameArray &names, int count, unsigned id)
{
    if (names.count() >= count && names.last() && names.last()->id() > id) {
        CGMapName *name = names.first();
        int i = count;
        i++;
        for (; name && --i >= 0; name = name->m_next)
            if (name->id() < id)
                return 1;
    }
    return 0;
}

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

void CGMapNameManager::placeLine(CGMapNameContext *view, SGMapNameLineSource *source, int type)
{
    CHBTrace trace(&traceFindPresortedLineName);
    if (!m_visibleKinds[type])
        return;
    int isPlaced = 0;
    CGMapNameLine *name = (CGMapNameLine *)m_names[type].find(source->m_id);
    if (name && name->CGMapName::isShown())
        return;
    if (m_modes[type] == 1 && (!name || !(hasInt(m_changes, 0) || hasInt(m_changes, 3)) || hasMask(m_changes, 22))
        && m_names[type].shownCount() >= m_styles->maximumCount(type))
        return;
    if (hasMask(m_updatedKinds, 1 << type) && name && name->refresh(view, m_device, (CGMapNameTileSource *)m_collection, m_modes[type], m_changes, source, 0)) {
        showName(name);
        isPlaced = 1;
    }
    if (hasMask(m_newKinds, 1 << type) && !isPlaced) {
        int isNew = 0;
        if (!hasMask(m_updatedKinds, 1 << type) & (name != 0)) {
            isPlaced = name->releaseImages(view, m_offset, m_device, m_tiles, m_modes[type]);
        } else {
            isNew = 1;
            name = new CGMapNameLine(source);
            if (name) {
                name->m_type = type;
                name->set(*source);
                if (name->update(view, (CGMapNameTileSource *)m_collection, source, (CGMapNameLineFilter *)this, m_modes[type]))
                    isPlaced = 1;
            }
        }
        if (name) {
            if (!isMissing(isPlaced)) {
                if (!isNew || m_names[type].append(name)) {
                    showName(name);
                    trace.info(textFoundPosition);
                } else {
                    delete name;
                }
            } else if (isNew) {
                delete name;
            }
        }
    }
}

int CGMapNameManager::placePresorted(CGMapNameContext *view)
{
    CHBTrace trace(&traceFindPresorted);
    unsigned kinds = m_newKinds & 6332;
    if (lacksKind(m_progress, 8)) {
        m_collection->startPresorted(m_modes[4] == 1, kinds);
        m_progress |= 1 << 8;
    }
    int isTimeLeft = view->isTimeLeft();
    SGMapNameSource *source;
    SGMapFoundName *found;
    while ((isTimeLeft == 1) & (kinds != 0)
           && (source = static_cast<SGMapNameSource *>(m_collection->nextPresorted(view, &m_vtables[1], 1, view->bufferRect(), m_hasShownMode, kinds)))
           && (found = source)) {
        trace.info(textType, found->m_type);
        switch (found->m_type) {
        case 4:
            placeCity(view, static_cast<SGMapNameSource *>(found), 0, 1);
            if (hasEarlierName(m_names[4], m_styles->maximumCount(4), found->m_id) && m_names[4].shownCount() >= m_styles->maximumCount(4))
                kinds &= ~(1 << 4);
            break;
        case 2: {
            SGMapNameSource *sign = static_cast<SGMapNameSource *>(found);
            placeStreetSign(view, (SGMapStreetSignSource *)sign);
            if (m_names[2].shownCount() >= m_styles->maximumCount(2))
                kinds &= ~(1 << 2);
            break;
        }
        case 3:
        case 7: {
            SGMapNameSource *line = static_cast<SGMapNameSource *>(found);
            placeLine(view, (SGMapNameLineSource *)line, found->m_type);
            if (m_names[found->m_type].shownCount() >= m_styles->maximumCount(found->m_type))
                kinds &= ~(1 << found->m_type);
            break;
        }
        case 5:
            placeArea(view, (SGMapNameAreaSource *)found);
            if (m_names[5].shownCount() >= m_styles->maximumCount(5))
                kinds &= ~(1 << 5);
            break;
        case 11:
        case 12: {
            SGMapNameSource *landmark = static_cast<SGMapNameSource *>(found);
            placeLandmark(view, *landmark, found->m_type);
            if (m_names[found->m_type].shownCount() >= m_styles->maximumCount(found->m_type))
                kinds &= ~(1 << found->m_type);
            break;
        }
        }
        isTimeLeft = view->isTimeLeft();
    }
    return isTimeLeft;
}
