/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-guess-branch-probability -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 _ZN13CGMapNameIconC1Ev=0x0929d838 _ZN24CGMapNameHighlightedIconC1Ev=0x0929d380 _ZN15SGMapNameSourceC1Ev=0x092a336c _ZN15SGMapNameSourceD1Ev=0x092a33c4 pthread_mutex_lock=0x0804c770 pthread_mutex_unlock=0x0804bd28 */
#define MAPNAME_FILE "s_099fe8b0"
#include "CGMapNameCollection.h"
#include "CGMapNameManager.h"
#include "CGMapNameTopTargetTMC.h"

class CGMapNameHighlightedIcon : public CGMapNameIcon {
public:
    CGMapNameHighlightedIcon();

private:
    int m_124[5];
};

class CGMapStylePOIHandler {
public:
    CGMapStylePOI *find(int id, unsigned subId) __asm__("FUN_09273004");
};

class CGMapStyleHandler {
public:
    int isHidden(int naming) const { return !((m_namingAttributes[naming] >> 8) & 1); }
    CGMapStylePOI *findPoi(const SGMapNameShapeInfo &info, unsigned subId)
    {
        CGMapStylePOI *style = 0;
        if (info.m_type == 6)
            style = m_points.find(info.m_class, subId);
        return style;
    }

    int m_0[268];
    CGMapStylePOIHandler m_points;
    int m_1076[301];
    int m_namingAttributes[13];
};


extern const CHBTraceInfo traceFinishPositions __asm__("d_09d85acc");
extern const char s_099ff140[] __asm__("s_099ff140");
extern const char s_099ff174[] __asm__("s_099ff174");
extern const char s_099ff198[] __asm__("s_099ff198");
extern const char s_099ff1c4[] __asm__("s_099ff1c4");
extern const char s_099ff1ec[] __asm__("s_099ff1ec");
extern const char s_099ff208[] __asm__("s_099ff208");
extern const char s_099ff228[] __asm__("s_099ff228");
extern const char s_099ff274[] __asm__("s_099ff274");
extern const char s_099ff29c[] __asm__("s_099ff29c");
extern const char s_099ff2c0[] __asm__("s_099ff2c0");
extern const char s_099ff2cc[] __asm__("s_099ff2cc");
extern const char s_099ff2fc[] __asm__("s_099ff2fc");
extern const char s_099ff354[] __asm__("s_099ff354");

inline void CGMapNameManager::markSource(const SGMapNameSource &source, int isPlaced)
{
    m_collection->markSource(source, isPlaced);
}

void CGMapNameManager::finishPositions(CGMapNameContext *view)
{
    CHBTrace trace(&traceFinishPositions);
    pthread_mutex_lock(m_mutex.m_0);
    trace.info(s_099ff140, m_isStateChanged, m_isSelectionChanged);
    if (m_isStateChanged) {
        CGMapNameTopTargetTMC *target;
        CGMapNameTopTargetTMC *sign;
        CGMapName *city;
        CGMapName *street;
        int item;
        CGMapNameIcon *icon;
        CGMapNameIconContainer *container;
        item = -1;
        container = 0;
        target = 0;
        sign = 0;
        city = 0;
        street = 0;
        findSelected(m_target, icon, container, target, sign, city, street, item);
        trace.info(s_099ff174, icon, sign);
        if (sign) {
            sign->release(m_device);
            sign->draw(m_device, m_modes[9], 0, (void *)m_styles->isHidden(9));
            sign = 0;
        }
        if (target) {
            target->release(m_device);
            target->draw(m_device, m_modes[0], 0, (void *)m_styles->isHidden(6));
            target = 0;
        }
        if (m_state == StateRoute)
            collectItems(view, 3);
        else
            collectItems(view, 1 << CategoryPoi);
        if (m_listener && isPoiState())
            notifySelection(m_listener);
        m_isStateChanged = 0;
    }
    if (m_target.m_tile == 1 && m_target.m_element == 1 && (m_target.m_28 || m_target.m_32)) {
        trace.info(s_099ff198);
        CGMapNameTopTargetTMC *target;
        CGMapNameTopTargetTMC *sign;
        CGMapName *city;
        CGMapName *street;
        int item;
        CGMapNameIcon *icon;
        CGMapNameIconContainer *container;
        container = 0;
        city = 0;
        item = -1;
        findSelected(m_target, icon, container, target, sign, city, street, item);
        if (!icon && !container) {
            trace.info(s_099ff1c4);
            trace.info(s_099ff1ec, m_target.m_position.x(), m_selection.m_position.y());
            trace.info(s_099ff208, m_selection.m_position.x(), m_selection.m_position.y());
            if (!m_selection.m_position.x() && !m_selection.m_position.y())
                m_selection = m_target;
            m_selection.m_type = KindNone;
            m_selection.m_element = 1;
            m_selection.m_tile = 1;
            m_target.m_element = 0;
            m_target.m_tile = 0;
            m_target.m_28 = 0;
            m_target.m_32 = 0;
            m_isSelectionChanged = 1;
        }
    }
    if (m_selection.m_type == 2) {
        CGMapName *name = m_names[4].m_first;
        while (name && m_selection.m_20 != name->id())
            name = name->m_next;
        m_isSelectionChanged = !name;
    }
    if (m_isSelectionChanged) {
        if (m_state == StateNone && !m_isContainerOpen) {
            m_target.m_type = KindNone;
            m_target.m_category = 999;
            if (m_listener)
                notifySelection(m_listener);
            m_device->draw63(-1, 0, 0);
        } else {
            int isHandled = 1;
            CGMapNameTopTargetTMC *target;
            CGMapNameTopTargetTMC *sign;
            CGMapName *city;
            CGMapName *street;
            int item;
            CGMapNameIcon *icon;
            CGMapNameIconContainer *container;
            CGMapNameTopTargetTMC *previousTarget;
            CGMapNameTopTargetTMC *previousSign;
            CGMapName *previousCity;
            CGMapName *previousStreet;
            CGMapNameIcon *previousIcon;
            CGMapNameIconContainer *previousContainer;
            item = -1;
            previousIcon = 0;
            previousContainer = 0;
            container = 0;
            city = 0;
            previousCity = 0;
            street = 0;
            previousStreet = 0;
            if (*m_pending) {
                trace.info(s_099ff228);
                if (m_selection.m_type == KindNone) {
                    m_selection.m_type = 0;
                    findSelected(m_selection, icon, container, target, sign, city, street, item);
                    m_selection.m_type = KindNone;
                    trace.info(s_099ff274, icon, container);
                    if (!icon && !container) {
                        icon = 0;
                        SGMapNameSource *source = m_collection->findPoi(m_selection.m_tile, m_selection.m_element, 0, 0, 1, 1);
                        SGMapNameSource created;
                        if (!source && m_selection.m_element && m_selection.m_tile) {
                            trace.info(s_099ff29c, m_selection.m_position.x(), m_selection.m_position.y());
                            SGMapNameShapeInfo info;
                            info.m_type = 6;
                            info.m_class = m_selection.m_36;
                            created.m_style = m_styles->findPoi(info, (unsigned short)m_selection.m_40);
                            if (created.m_style) {
                                created.m_type = CategoryPoi;
                                created.m_priority = m_selection.m_36;
                                created.m_element = m_selection.m_element;
                                created.m_tile = m_selection.m_tile;
                                created.m_globalLow = m_selection.m_28;
                                created.m_globalHigh = m_selection.m_32;
                                SGMapNamePoint position(m_selection.m_position);
                                created.m_position = position;
                                source = &created;
                            }
                        }
                        if (source) {
                            trace.info(s_099ff2c0);
                            CGMapNameIcon *name = source->m_state == 2 ? new CGMapNameHighlightedIcon : new CGMapNameIcon;
                            if (name) {
                                name->m_type = CategoryPoi;
                                name->set(view, *source);
                                collisionState().setSignsPlaced(0);
                                int isSelected = source->m_state == 1;
                                if (name->place(view, 0, *drawnTypes(), modeOf(CategoryPoi), isSelected) &&
                                    m_names[CategoryPoi].append(name)) {
                                    int x = name->position().m_x;
                                    trace.info(s_099ff2cc, x, name->position().m_y);
                                    showName(name);
                                    name->draw(m_device, m_modes[CategoryPoi], 0, (void *)m_styles->isHidden(CategoryPoi));
                                    if (source != &created)
                                        markSource(*source, 1);
                                    else
                                        name->m_isRemoved = 1;
                                    m_selection.m_type = 0;
                                } else {
                                    delete name;
                                    if (source != &created)
                                        markSource(*source, 0);
                                }
                                collisionState().setSignsPlaced(1);
                            }
                        }
                    } else {
                        m_selection.m_type = 0;
                    }
                }
            }
            findSelected(m_target, previousIcon, previousContainer, previousTarget, previousSign, previousCity, previousStreet, item);
            findSelected(m_selection, icon, container, target, sign, city, street, item);
            if (m_selection.m_type == 2 && m_selection.m_tile && !city) {
                isHandled = 0;
                SGMapNameShapeInfo info;
                if (m_collection->findCity(m_selection.m_tile, m_selection.m_element, m_selection.m_20, m_selection.m_position, info)) {
                    SGMapNameSource *source = m_collection->findCity(m_selection.m_tile, m_selection.m_element);
                    if (source) {
                        SGMapNameKinds kinds = m_modes[UpdatedKinds];
                        m_modes[UpdatedKinds] |= 1 << 4;
                        city = (CGMapName *)placeCity(view, source, 1, isHandled);
                        m_modes[UpdatedKinds] = kinds;
                        isHandled = city != 0;
                    }
                }
            }
            trace.info(s_099ff2fc, previousIcon, previousContainer, previousSign);
            trace.info(s_099ff354, icon, container, sign);
            if (previousIcon) {
                previousIcon->m_flag4 = 0;
                previousIcon->release(m_device);
                if (icon != previousIcon && previousIcon->m_isRemoved) {
                    if (m_names[CategoryPoi].remove(previousIcon)) {
                        delete previousIcon;
                        previousIcon = 0;
                    }
                } else {
                    previousIcon->draw(m_device, m_modes[CategoryPoi], 0, (void *)m_styles->isHidden(CategoryPoi));
                }
            }
            if (previousContainer) {
                previousContainer->m_flag4 = 0;
                previousContainer->release(m_device);
                previousContainer->drawEntries(m_device, m_modes[CategoryPoi], -1, (void *)m_styles->isHidden(CategoryPoi));
            }
            if (previousTarget) {
                previousTarget->m_flag4 = 0;
                previousTarget->release(m_device);
                previousTarget->draw(m_device, m_modes[0], 0, (void *)m_styles->isHidden(CategoryPoi));
            }
            if (previousSign) {
                previousSign->m_flag4 = 0;
                previousSign->release(m_device);
                previousSign->draw(m_device, m_modes[9], 0, (void *)m_styles->isHidden(CategoryPoi));
            }
            if (previousCity) {
                previousCity->m_flag4 = 0;
                previousCity->release(m_device);
                previousCity->draw(m_device, m_modes[4], 0, (void *)m_styles->isHidden(4));
            }
            if (previousStreet) {
                previousStreet->m_flag4 = 0;
                previousStreet->release(m_device);
                previousStreet->draw(m_device, m_modes[3], 0, (void *)m_styles->isHidden(3));
            }
            if (icon || m_isContainerOpen) {
                SGMapNamePoint position(0, 0);
                if (m_isContainerOpen) {
                    findOpenContainer()->iconPosition(m_containerItem, position);
                } else if (icon) {
                    position = icon->position();
                    view->context3(position);
                } else {
                    hbAssertFailed(2109, mapNameFile);
                }
                m_device->draw63(20, position.m_x, position.m_y);
            }
            if (container) {
                SGMapNamePoint position(0, 0);
                if (m_isContainerOpen) {
                    findOpenContainer()->iconPosition(m_containerItem, position);
                } else {
                    position = container->position();
                    view->context3(position);
                }
                m_device->draw63(20, position.m_x, position.m_y);
            }
            if (target) {
                target->m_flag4 = 1;
                target->release(m_device);
                target->draw(m_device, m_modes[0], 1, (void *)m_styles->isHidden(CategoryPoi));
            }
            if (sign) {
                sign->m_flag4 = 1;
                sign->release(m_device);
                sign->draw(m_device, m_modes[9], 1, (void *)m_styles->isHidden(CategoryPoi));
            }
            if (city) {
                city->m_flag4 = 1;
                city->release(m_device);
                city->draw(m_device, m_modes[4], 1, (void *)m_styles->isHidden(4));
            } else if (m_selection.m_type == 2) {
                SGMapNameSource *source = m_collection->findCity(m_selection.m_tile, m_selection.m_element);
                if (source) {
                    CGMapName *name = (CGMapName *)placeCity(view, source, 1, 1);
                    if (name)
                        name->m_flag4 = 1;
                }
            }
            if (street) {
                street->m_flag4 = 1;
                street->release(m_device);
                street->draw(m_device, m_modes[3], 1, (void *)m_styles->isHidden(3));
            }
            if (isHandled) {
                m_target = m_selection;
                m_selection.m_element = 0;
                m_selection.m_tile = 0;
                m_selection.m_28 = 0;
                m_selection.m_32 = 0;
                m_selection.m_20 = 0;
                m_selection.m_position.set(0, 0);
            }
        }
        m_isSelectionChanged = 0;
    }
    pthread_mutex_unlock(m_mutex.m_0);
}
