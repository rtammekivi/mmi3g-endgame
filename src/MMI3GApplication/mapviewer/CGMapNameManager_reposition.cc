/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __udivdi3_i4=0x0804c428 _ZN13CGMapNameRectC1ERK14SGMapNamePointRK13SGMapNameSize=0x080bc2a0 _ZN13CGMapNameRectC1ERKS_=0x08121ba0 __fpscr_values=0x09a61230 */
#define MAPNAME_FILE "s_099fe8b0"
#include "CGMapNameArea.h"
#include "CGMapNameCollection.h"
#include "CGMapNameIconWithText.h"
#include "CGMapNameLine.h"
#include "CGMapNameManager.h"
#include "CGMapNameTopTargetTMC.h"
#include "CGMapStatistics.h"

class CGMapNameStreetSign : public CGMapName {
public:
    virtual int indexOf(const SGMapNamePoint &from, const SGMapNamePoint &to);
    virtual int sign19();
    virtual void sign20();
    virtual int sign21();
    virtual int sign22();
    virtual int refresh(CGMapNameContext *view, int changes, SGMapStreetSignSource *source, CGMapNameDrawContext *context,
                        CGMapNameTileSource *tiles, int mode);
};

class CGMapStyleHandler {
public:
    int m_0[370];
    CGMapTmcStyle m_maneuver;
};

extern const CHBTraceInfo traceTryReposition __asm__("d_09d85b50");
extern const char s_tryReposition[] __asm__("s_099fea94");
extern const char s_groupType[] __asm__("s_099feaa4");
extern const char s_notFound[] __asm__("s_099fe894");
extern const char s_found[] __asm__("s_099fe88c");
extern const char s_targetItem[] __asm__("s_099fead8");
extern const char s_targetName[] __asm__("s_099feaf0");
extern const char s_containerState[] __asm__("s_099feb04");
extern const char s_geoBoundary[] __asm__("s_099feb28");
extern const char s_pointType[] __asm__("s_099febb0");
extern const char s_notFoundItem[] __asm__("s_099feb98");
extern const char s_setLocated[] __asm__("s_099febe0");
extern const char s_setGlobalLocated[] __asm__("s_099febf8");
extern const char s_foundItemColon[] __asm__("s_099febcc");
extern const char s_isTargetPoi[] __asm__("s_099feb48");
extern const char s_foundItem[] __asm__("s_099feb84");
extern const char s_maneuver[] __asm__("s_099fe81c");
extern const char s_geoPosition[] __asm__("s_099fe87c");
extern const char s_notUpdated[] __asm__("s_099fec38");
extern const char s_updated[] __asm__("s_099fec20");
extern const char s_timeNeeded[] __asm__("s_099fec54");

static inline int isLine(unsigned type) { return type == 3 || type == 7; }

static inline bool lacksKind(unsigned kinds, int kind) { return !((kinds >> kind) & 1); }

inline void CGMapNameManager::markSource(const SGMapNameSource &source, int isPlaced)
{
    m_collection->markSource(source, isPlaced);
}

int CGMapNameManager::updateNames(unsigned type, CGMapNameContext *const view)
{
    CHBTrace trace(&traceTryReposition);
    if (trace.isEnabled(8)) {
        mapTestTimers.start(s_tryReposition, mapNameFile, s_tryReposition, 346, 1);
        trace.info(s_groupType, type);
    }
    if (!m_visibleKinds[type])
        m_names[type].clear();
    if (type == 5) {
        CGMapNameArea *name = (CGMapNameArea *)m_names[5].m_first;
        while (name) {
            if (name->update(view, m_device, m_changes, m_modes[5])) {
                showName(name);
                trace.info(s_found);
                name = (CGMapNameArea *)name->m_next;
            } else {
                trace.info(s_notFound);
                setShown(name, 0);
                name = (CGMapNameArea *)name->m_next;
            }
        }
    }
    if (type == 9) {
        for (CGMapNameTopTargetTMC *name = (CGMapNameTopTargetTMC *)m_names[9].m_first; name; name = (CGMapNameTopTargetTMC *)name->m_next) {
            CGMapPlacedTarget *target = m_collection->findTarget(name->m_geoPosition, name->m_id, name->m_index);
            if (target)
                trace.info(s_targetItem, target->m_target.m_type, target->m_target.m_x, target->m_target.m_y);
            trace.info(s_targetName, name->m_type, name->m_geoPosition.x(), name->m_geoPosition.y());
            int wasShown = name->isShown();
            if (target && (name->place(view, m_changes, m_device, m_modes[9]) ||
                           (lacksKind(m_newKinds, 9) && name->show(view, m_modes[9], m_device, validator(), 1)))) {
                trace.info(s_found);
                showName(name);
                target->m_isPlaced = 1;
            } else {
                trace.info(s_notFound);
                if (wasShown)
                    collisions()->remove(name);
                setShown(name, 0);
                if (target)
                    target->m_isPlaced = 0;
            }
        }
        if (!m_isJustRotated || hasMask(m_newKinds, 1 << 9))
            releaseHidden(9);
    }
    if (type == CategoryPoi) {
        CGMapNameRect unused(SGMapNamePoint(0, 0), SGMapNameSize(0, 0));
        CGMapNameRect area(view->bufferRect());
        trace.info(s_containerState, m_density, m_changes);
        trace.info(s_geoBoundary, area.x(), area.y(), area.right(), area.bottom());
        if (m_density && hasMask(m_changes, 6)) {
            m_collection->clearMarks(CategoryPoi);
            releaseNames(m_device, CategoryPoi);
            m_names[CategoryPoi].clear();
        } else if (m_density && hasKind(m_changes, 0) && lacksKind(m_changes, 2) && lacksKind(m_changes, 1)) {
            m_collection->clearMarks(CategoryPoi);
            CGMapNameIcon *icon = (CGMapNameIcon *)m_names[CategoryPoi].first();
            while (icon) {
                bool isFound = false;
                CGMapNameIconContainer *container = (CGMapNameIconContainer *)icon->container();
                if (container) {
                    if (container->updatePosition(view, m_modes[CategoryPoi])) {
                        container->removeFrom((CGMapCollision *)m_collection, (void *)1);
                        container->addCollisions(collisions());
                        isFound = true;
                    }
                    setShown(icon, isFound);
                    icon = (CGMapNameIcon *)icon->m_next;
                } else {
                    CGMapNameIcon *next = (CGMapNameIcon *)icon->m_next;
                    unsigned long long tile = icon->m_tile;
                    unsigned short element = icon->m_element;
                    int low = icon->m_globalLow;
                    int high = icon->m_globalHigh;
                    SGMapNameSource *source = collection()->findPoi(tile, element, low, high, 0, 0);
                    trace.info(s_isTargetPoi, icon->m_state == 1);
                    if ((source || icon->m_state == 1) && icon->update(view, source, m_changes, m_device, m_modes[CategoryPoi])) {
                        trace.info(s_foundItem, source);
                        showName(icon);
                        if (source)
                            markSource(*source, 1);
                    } else {
                        trace.info(s_notFoundItem, source);
                        setShown(icon, 0);
                        if (source)
                            markSource(*source, 0);
                    }
                    icon = next;
                }
            }
            if (!m_isJustRotated || hasMask(m_newKinds, 1 << CategoryPoi))
                releaseHidden(CategoryPoi);
        } else {
            CGMapNameIcon *icon = (CGMapNameIcon *)m_names[CategoryPoi].first();
            while (icon) {
                trace.info(s_pointType, icon->m_state, icon->m_geoPosition.x(), icon->m_geoPosition.y());
                CGMapNameIcon *next = (CGMapNameIcon *)icon->m_next;
                CGMapNameIconContainer *container = (CGMapNameIconContainer *)icon->container();
                if (container) {
                    bool isFound = false;
                    if (container->updatePosition(view, m_modes[CategoryPoi])) {
                        container->removeFrom((CGMapCollision *)m_collection, (void *)1);
                        container->addCollisions(collisions());
                        isFound = true;
                    }
                    setShown(icon, isFound);
                } else {
                    unsigned long long tile = icon->m_tile;
                    unsigned short element = icon->m_element;
                    int low = icon->m_globalLow;
                    int high = icon->m_globalHigh;
                    SGMapNameSource *source = collection()->findPoi(tile, element, low, high, 0, 0);
                    if ((source || icon->m_state == 1) && icon->update(view, source, m_changes, m_device, m_modes[CategoryPoi])) {
                        showName(icon);
                        trace.info(s_foundItemColon, source);
                        if (source)
                            markSource(*source, 1);
                        if (icon->m_state == 1)
                            m_collection->mark((unsigned)icon->m_globalLow, icon->m_globalHigh, CategoryPoi, 1);
                    } else {
                        trace.info(s_notFoundItem, source);
                        if (source) {
                            trace.info(s_setLocated);
                            markSource(*source, 0);
                        }
                        if (icon->m_state == 1) {
                            trace.info(s_setGlobalLocated, icon->m_globalLow, icon->m_globalHigh);
                            ((CGMapCollision *)m_collection)->removeGlobal(icon->m_globalLow, icon->m_globalHigh, CategoryPoi, 0, &icon->m_geoPosition);
                        }
                        setShown(icon, 0);
                    }
                }
                icon = next;
            }
            if (!m_isJustRotated || hasMask(m_newKinds, 1 << CategoryPoi))
                releaseHidden(CategoryPoi);
        }
    } else if (type == 10) {
        for (CGMapName *name = m_names[10].m_first; name; name = name->m_next) {
            collisions()->remove(name);
            setShown(name, 0);
        }
        m_collection->beginManeuvers();
        CGMapTmcStyle *style = &m_styles->m_maneuver;
        SGMapNamePlace *place;
        while ((place = m_collection->nextManeuver(1, view->bufferRect()))) {
            trace.info(s_maneuver, place->m_x, place->m_y, place->m_id);
            for (CGMapNameTopTargetTMC *name = (CGMapNameTopTargetTMC *)m_names[10].m_first; name; name = (CGMapNameTopTargetTMC *)name->m_next) {
                if (name->m_id == place->m_id) {
                    name->set(view, *(const SGMapTopTargetSource *)place, style);
                    if (name->place(view, m_changes, m_device, m_modes[10])) {
                        showName(name);
                        place->m_isPlaced = 1;
                        trace.info(s_found);
                    } else {
                        setShown(name, 0);
                        place->m_isPlaced = 0;
                        trace.info(s_notFound);
                    }
                    break;
                }
            }
        }
        if (!m_isJustRotated || hasMask(m_newKinds, 1 << 10))
            releaseHidden(10);
    }
    if (type < 2) {
        if (m_requestedState == StateRoute)
            collisionState().setSignsPlaced(0);
        m_names[type].beginUpdate();
        m_collection->beginTmcSigns(type);
        CGMapPlacedTmcSign *sign;
        while ((sign = m_collection->nextTmcSign(view, type, 0, view->bufferRect()))) {
            trace.info(s_geoPosition, sign->m_sign.m_position.m_x, sign->m_sign.m_position.m_y);
            if (sign->m_style && sign->m_style->isVisible()) {
                CGMapNameTopTargetTMC *name = (CGMapNameTopTargetTMC *)m_names[type].find(*(const SGMapNameLineSource *)sign);
                if (name) {
                    if (name->place(view, m_changes, m_device, m_modes[type])) {
                        trace.info(s_updated);
                        showName(name);
                        sign->m_isPlaced = 1;
                    } else {
                        trace.info(s_notUpdated);
                        sign->m_isPlaced = 0;
                    }
                } else {
                    sign->m_isPlaced = 0;
                }
            }
        }
        releaseHidden(type);
        collisionState().setSignsPlaced(1);
    }
    if (isLine(type)) {
        for (CGMapNameLine *name = (CGMapNameLine *)m_names[type].m_first; name; name = (CGMapNameLine *)name->m_next) {
            if (name->refresh(view, m_device, m_collection, m_modes[type], m_changes, 0, 0)) {
                trace.info(s_found);
                showName(name);
            } else {
                trace.info(s_notFound);
                setShown(name, 0);
            }
        }
        if (!m_isJustRotated || m_newKinds & (1 << type))
            releaseHidden(type);
        return 1;
    }
    if (type == 2) {
        for (CGMapNameStreetSign *name = (CGMapNameStreetSign *)m_names[2].m_first; name; name = (CGMapNameStreetSign *)name->m_next) {
            if (name->refresh(view, m_changes, 0, m_device, m_collection, (m_newKinds >> 2) & 1)) {
                trace.info(s_found);
                showName(name);
            } else {
                trace.info(s_notFound);
                setShown(name, 0);
            }
        }
        if (!m_isJustRotated || hasMask(m_newKinds, 1 << 2))
            releaseHidden(type);
        return 1;
    }
    if (type == 4) {
        SGMapNameShapeInfo info;
        CGMapNameIconWithText *name = (CGMapNameIconWithText *)m_names[type].m_first;
        info.m_rank = 0x7fffffff;
        for (; name; name = (CGMapNameIconWithText *)name->m_next) {
            unsigned long long tile = name->m_tile;
            unsigned short element = name->m_element;
            const SGMapNamePoint &position = name->m_geoPosition;
            SGMapNameSource *source = m_collection->findCity(tile, element, name->id(), position, info);
            if (source && info.m_rank >= view->m_minimumPriority &&
                name->show(view, (int)validator(), *source, m_changes, m_device, m_modes[4], *m_drawnTypes, 1)) {
                trace.info(s_found);
                showName(name);
            } else {
                trace.info(s_notFound);
                setShown(name, 0);
            }
        }
        if (view->isPerspective() || !m_isJustRotated)
            releaseHidden(type);
    }
    if (type == 11 || type == 12) {
        for (CGMapNameIcon *name = (CGMapNameIcon *)m_names[type].m_first; name; name = (CGMapNameIcon *)name->m_next) {
            SGMapNameSource *source;
            if ((!m_isZoomingOut || !(m_newKinds & (1 << type))) && (source = m_collection->source(name, type)) &&
                name->update(view, source, m_changes, m_device, m_modes[type])) {
                name->addCollisions(collisions());
                markSource(*source, 1);
                markShown(name);
            } else {
                setShown(name, 0);
            }
        }
        if (!m_isJustRotated)
            releaseHidden(type);
    }
    if (trace.isEnabled(8))
        trace.info(s_timeNeeded, mapTestTimers.stopMilliseconds(s_tryReposition) / 1000.0);
    return 1;
}
